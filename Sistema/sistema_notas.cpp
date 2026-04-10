#include "sistema_notas.hpp"

#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <vector>

#include "../Utilidades/utilidades.hpp"
#include "../Validacion/validacion.hpp"

using namespace std;

namespace sistema {

SistemaNotas::SistemaNotas()
    : carrerasValidas_({"Ingenieria", "Medicina", "Derecho", "Administracion", "Psicologia", "Arquitectura"}),
      pesoP1(0.30),
      pesoP2(0.30),
      pesoP3(0.40),
      notaMinima(60.0),
      notaMinimaHonor(90.0),
      asistenciaMinima(75.0),
      aprobados(0),
      reprobados(0) {}

void SistemaNotas::registrarLog(const string& evento) {
    if (static_cast<int>(logEventos.size()) >= MAX_LOG) {
        logEventos.erase(logEventos.begin());
    }
    string registro = "[" + util::obtenerFechaActual() + " " + util::obtenerHoraActual() + "] " + evento;
    logEventos.push_back(registro);
}

void SistemaNotas::menu() const {
    cout << endl;
    cout << util::lineaSeparadora(55, '*') << endl;
    cout << "*   SISTEMA DE GESTION DE NOTAS                     *" << endl;
    cout << "*   Instituto Tecnologico ABC                        *" << endl;
    cout << "*   " << util::obtenerFechaActual() << " | " << util::obtenerHoraActual() << "                           *"
              << endl;
    cout << util::lineaSeparadora(55, '*') << endl;
    cout << "  1. Agregar estudiante" << endl;
    cout << "  2. Ver todos los estudiantes" << endl;
    cout << "  3. Calcular nota final de un estudiante" << endl;
    cout << "  4. Calcular notas de todos" << endl;
    cout << "  5. Buscar estudiante" << endl;
    cout << "  6. Estadisticas del curso" << endl;
    cout << "  7. Modificar pesos de evaluacion" << endl;
    cout << "  8. Tabla de honor" << endl;
    cout << "  9. Editar estudiante" << endl;
    cout << " 10. Retirar/Reinscribir estudiante" << endl;
    cout << " 11. Reporte por carrera" << endl;
    cout << " 12. Exportar notas a archivo" << endl;
    cout << " 13. Estudiantes en riesgo academico" << endl;
    cout << " 14. Ver historial de boletas" << endl;
    cout << " 15. Ver log del sistema" << endl;
    cout << "  0. Salir" << endl;
    cout << util::lineaSeparadora(55, '-') << endl;

    int activos = 0;
    for (const modelo::Estudiante& estudiante : estudiantes_) {
        if (estudiante.estaInscrito()) activos++;
    }

    cout << "  Estudiantes inscritos: " << activos << "/" << estudiantes_.size() << endl;
    cout << "Seleccione: ";
}

double SistemaNotas::calcularFinal(int idx) {
    modelo::Estudiante& estudiante = estudiantes_[idx];
    double final = estudiante.getNota1() * pesoP1 + estudiante.getNota2() * pesoP2 + estudiante.getNota3() * pesoP3;
    final = util::redondear(final, 2);
    estudiante.setNotaFinal(final);
    return final;
}

string SistemaNotas::obtenerLetra(double nota) const {
    if (nota >= 90) return "A";
    if (nota >= 80) return "B";
    if (nota >= 70) return "C";
    if (nota >= 60) return "D";
    return "F";
}

string SistemaNotas::obtenerEstado(double nota) const {
    if (nota >= notaMinima) return "APROBADO";
    return "REPROBADO";
}

string SistemaNotas::obtenerEstadoAsistencia(double asistencia) const {
    if (asistencia >= asistenciaMinima) return "Cumple";
    return "NO CUMPLE";
}

bool SistemaNotas::estaEnRiesgo(int idx) {
    double final = calcularFinal(idx);
    double asistencia = estudiantes_[idx].getAsistencia();

    if (final >= 55.0 && final <= 65.0) return true;
    if (asistencia < asistenciaMinima && final < 70.0) return true;
    if (final < notaMinima) return true;
    return false;
}

void SistemaNotas::agregarEstudiante() {
    if (static_cast<int>(estudiantes_.size()) >= MAX_ESTUDIANTES) {
        cout << "ERROR: Capacidad maxima alcanzada (80 estudiantes)." << endl;
        registrarLog("ERROR: Intento de registro con capacidad maxima");
        return;
    }

    cout << "\n--- REGISTRO DE NUEVO ESTUDIANTE ---" << endl;

    string nombre;
    bool nombreValido = false;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    do {
        cout << "Nombre completo: ";
        getline(cin, nombre);
        nombre = util::recortarEspacios(nombre);

        if (!validacion::validarNombre(nombre)) {
            cout << "Error: Nombre invalido (3-60 caracteres, solo letras y espacios)." << endl;
        } else {
            nombreValido = true;
        }
    } while (!nombreValido);

    string matricula;
    bool matriculaValida = false;
    do {
        cout << "Matricula (formato AAAA-NNNN): ";
        getline(cin, matricula);
        matricula = util::recortarEspacios(matricula);

        if (!validacion::validarMatricula(matricula)) {
            cout << "Error: Formato invalido. Use 4 letras, guion, 4 numeros." << endl;
        } else if (!validacion::validarMatriculaUnica(matricula, estudiantes_)) {
            cout << "Error: Ya existe un estudiante con esa matricula." << endl;
        } else {
            matricula = util::aMayusculas(matricula);
            matriculaValida = true;
        }
    } while (!matriculaValida);

    cout << "Carreras disponibles: ";
    for (size_t i = 0; i < carrerasValidas_.size(); i++) {
        cout << carrerasValidas_[i];
        if (i + 1 < carrerasValidas_.size()) cout << ", ";
    }
    cout << endl;

    string carrera;
    bool carreraValida = false;
    do {
        cout << "Carrera: ";
        getline(cin, carrera);
        carrera = util::recortarEspacios(carrera);

        if (!validacion::validarCarrera(carrera, carrerasValidas_)) {
            cout << "Error: Carrera no valida." << endl;
        } else {
            for (const string& valida : carrerasValidas_) {
                if (util::compararIgnorandoCase(carrera, valida)) {
                    carrera = valida;
                    break;
                }
            }
            carreraValida = true;
        }
    } while (!carreraValida);

    int semestre = validacion::validarEntradaEntera("Semestre (1-12): ", 1, 12);
    double nota1 = validacion::validarEntradaDecimal("Nota parcial 1 (0-100): ", 0, 100);
    double nota2 = validacion::validarEntradaDecimal("Nota parcial 2 (0-100): ", 0, 100);
    double nota3 = validacion::validarEntradaDecimal("Nota parcial 3 (0-100): ", 0, 100);
    double asistencia = validacion::validarEntradaDecimal("Porcentaje de asistencia (0-100): ", 0, 100);

    modelo::Estudiante nuevo(nombre, matricula, carrera, semestre, nota1, nota2, nota3, asistencia, true);
    estudiantes_.push_back(nuevo);

    cout << "\nEstudiante '" << nombre << "' registrado con matricula " << matricula << "." << endl;
    registrarLog("Estudiante registrado: " + nombre + " (" + matricula + ", " + carrera + ", Sem " +
                to_string(semestre) + ")");
}

void SistemaNotas::verEstudiantes() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes registrados." << endl;
        return;
    }

    cout << "\n" << util::lineaSeparadora(120, '=') << endl;
    cout << util::rellenarDerecha("ID", 5) << util::rellenarDerecha("NOMBRE", 25)
              << util::rellenarDerecha("MATRICULA", 12) << util::rellenarDerecha("CARRERA", 16)
              << util::rellenarDerecha("SEM", 5) << util::rellenarDerecha("P1", 7)
              << util::rellenarDerecha("P2", 7) << util::rellenarDerecha("P3", 7)
              << util::rellenarDerecha("FINAL", 8) << util::rellenarDerecha("ASIST", 8)
              << util::rellenarDerecha("ESTADO", 12) << endl;
    cout << util::lineaSeparadora(120, '-') << endl;

    for (size_t i = 0; i < estudiantes_.size(); i++) {
        const modelo::Estudiante& est = estudiantes_[i];
        string estado = est.estaInscrito() ? "Inscrito" : "Retirado";

        cout << util::rellenarDerecha(to_string(i + 1), 5)
                  << util::rellenarDerecha(est.getNombre(), 25)
                  << util::rellenarDerecha(est.getMatricula(), 12)
                  << util::rellenarDerecha(est.getCarrera(), 16)
                  << util::rellenarDerecha(to_string(est.getSemestre()), 5)
                  << util::rellenarDerecha(util::formatoNota(est.getNota1()), 7)
                  << util::rellenarDerecha(util::formatoNota(est.getNota2()), 7)
                  << util::rellenarDerecha(util::formatoNota(est.getNota3()), 7)
                  << util::rellenarDerecha(util::formatoNota(est.getNotaFinal()), 8)
                  << util::rellenarDerecha(util::formatoNota(est.getAsistencia()) + "%", 8)
                  << util::rellenarDerecha(estado, 12) << endl;
    }

    cout << util::lineaSeparadora(120, '=') << endl;
    cout << "Total: " << estudiantes_.size() << " estudiantes" << endl;
    registrarLog("Consulta de lista de estudiantes");
}

void SistemaNotas::calcularNotaIndividual() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes." << endl;
        return;
    }

    int num = validacion::validarEntradaEntera(
        "Numero de estudiante (1-" + to_string(estudiantes_.size()) + "): ", 1,
        static_cast<int>(estudiantes_.size()));
    num--;

    modelo::Estudiante& est = estudiantes_[num];
    if (!est.estaInscrito()) {
        cout << "ADVERTENCIA: Este estudiante esta RETIRADO." << endl;
        cout << "Desea continuar? (s/n): ";
        char resp;
        cin >> resp;
        if (resp != 's' && resp != 'S') return;
    }

    double final = calcularFinal(num);
    string letra = obtenerLetra(final);
    string estado = obtenerEstado(final);
    string estadoAsistencia = obtenerEstadoAsistencia(est.getAsistencia());

    cout << "\n" << util::lineaSeparadora(55, '=') << endl;
    cout << "         BOLETA DE CALIFICACIONES" << endl;
    cout << "         " << util::obtenerFechaActual() << endl;
    cout << util::lineaSeparadora(55, '=') << endl;
    cout << "Estudiante:  " << est.getNombre() << endl;
    cout << "Matricula:   " << est.getMatricula() << endl;
    cout << "Carrera:     " << est.getCarrera() << endl;
    cout << "Semestre:    " << est.getSemestre() << endl;
    cout << util::lineaSeparadora(55, '-') << endl;
    cout << "CALIFICACIONES:" << endl;
    cout << "  Parcial 1 (" << pesoP1 * 100 << "%): " << util::formatoNota(est.getNota1()) << "  ->  "
              << util::formatoNota(est.getNota1() * pesoP1) << " pts" << endl;
    cout << "  Parcial 2 (" << pesoP2 * 100 << "%): " << util::formatoNota(est.getNota2()) << "  ->  "
              << util::formatoNota(est.getNota2() * pesoP2) << " pts" << endl;
    cout << "  Parcial 3 (" << pesoP3 * 100 << "%): " << util::formatoNota(est.getNota3()) << "  ->  "
              << util::formatoNota(est.getNota3() * pesoP3) << " pts" << endl;
    cout << util::lineaSeparadora(55, '-') << endl;
    cout << "  NOTA FINAL: " << util::formatoNota(final) << " (" << letra << ") - " << estado << endl;
    cout << util::lineaSeparadora(55, '-') << endl;
    cout << "ASISTENCIA:" << endl;
    cout << "  " << util::barraProgreso(est.getAsistencia()) << endl;
    cout << "  Estado: " << estadoAsistencia << " (minimo: " << asistenciaMinima << "%)" << endl;

    if (est.getAsistencia() < asistenciaMinima && final >= notaMinima) {
        cout << "\n  *** ADVERTENCIA: Aprobado por nota pero NO cumple asistencia ***" << endl;
    }

    if (estaEnRiesgo(num)) {
        cout << "\n  >>> ALERTA: ESTUDIANTE EN RIESGO ACADEMICO <<<" << endl;
    }

    cout << util::lineaSeparadora(55, '=') << endl;

    if (static_cast<int>(historialBoletas.size()) >= MAX_HISTORIAL) {
        historialBoletas.erase(historialBoletas.begin());
    }

    RegistroBoleta registro;
    registro.alumno = est.getNombre();
    registro.fecha = util::obtenerFechaActual();
    registro.nota = final;
    historialBoletas.push_back(registro);

    registrarLog("Boleta generada para: " + est.getNombre() + " - Final: " + util::formatoNota(final) + " (" +
                letra + ")");
}

void SistemaNotas::calcularTodas() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes." << endl;
        return;
    }

    aprobados = 0;
    reprobados = 0;

    cout << "\n" << util::lineaSeparadora(80, '=') << endl;
    cout << "                NOTAS FINALES - " << util::obtenerFechaActual() << endl;
    cout << util::lineaSeparadora(80, '=') << endl;
    cout << util::rellenarDerecha("NOMBRE", 25) << util::rellenarDerecha("CARRERA", 16)
              << util::rellenarDerecha("FINAL", 8) << util::rellenarDerecha("LETRA", 7)
              << util::rellenarDerecha("ESTADO", 12) << util::rellenarDerecha("ASIST", 10) << endl;
    cout << util::lineaSeparadora(80, '-') << endl;

    for (size_t i = 0; i < estudiantes_.size(); i++) {
        modelo::Estudiante& est = estudiantes_[i];
        if (!est.estaInscrito()) continue;

        double final = calcularFinal(static_cast<int>(i));
        string estado = obtenerEstado(final);
        string letra = obtenerLetra(final);
        string estadoAsistencia = obtenerEstadoAsistencia(est.getAsistencia());

        cout << util::rellenarDerecha(est.getNombre(), 25) << util::rellenarDerecha(est.getCarrera(), 16)
                  << util::rellenarDerecha(util::formatoNota(final), 8) << util::rellenarDerecha(letra, 7)
                  << util::rellenarDerecha(estado, 12) << util::rellenarDerecha(estadoAsistencia, 10) << endl;

        if (final >= notaMinima) {
            aprobados++;
        } else {
            reprobados++;
        }
    }

    cout << util::lineaSeparadora(80, '-') << endl;
    cout << "Aprobados: " << aprobados << " | Reprobados: " << reprobados << endl;
    cout << util::lineaSeparadora(80, '=') << endl;

    registrarLog("Calculo masivo de notas realizado");
}

void SistemaNotas::buscarEstudiante() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes." << endl;
        return;
    }

    cout << "Buscar por: 1) Nombre  2) Matricula  3) Carrera" << endl;
    int tipo = validacion::validarEntradaEntera("Opcion: ", 1, 3);

    cout << "Texto a buscar: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string busqueda;
    getline(cin, busqueda);
    busqueda = util::recortarEspacios(busqueda);

    bool encontrado = false;
    int resultados = 0;

    cout << "\n--- RESULTADOS ---" << endl;
    for (size_t i = 0; i < estudiantes_.size(); i++) {
        const modelo::Estudiante& est = estudiantes_[i];
        bool coincide = false;

        if (tipo == 1) coincide = util::contieneTexto(est.getNombre(), busqueda);
        if (tipo == 2) coincide = util::contieneTexto(est.getMatricula(), busqueda);
        if (tipo == 3) coincide = util::contieneTexto(est.getCarrera(), busqueda);

        if (coincide) {
            string estado = est.estaInscrito() ? "Inscrito" : "Retirado";
            cout << "#" << i + 1 << " | " << est.getNombre() << " | " << est.getMatricula() << " | "
                      << est.getCarrera() << " | Sem " << est.getSemestre() << " | Final: "
                      << util::formatoNota(est.getNotaFinal()) << " | " << estado << endl;
            encontrado = true;
            resultados++;
        }
    }

    if (!encontrado) {
        cout << "No se encontraron resultados." << endl;
    } else {
        cout << "Total encontrados: " << resultados << endl;
    }

    registrarLog("Busqueda: '" + busqueda + "' - " + to_string(resultados) + " resultados");
}

void SistemaNotas::estadisticas() {
    if (estudiantes_.empty()) {
        cout << "No hay datos." << endl;
        return;
    }

    double suma = 0.0;
    double maxNota = 0.0;
    double minNota = 100.0;
    string mejorAlumno;
    string peorAlumno;

    aprobados = 0;
    reprobados = 0;

    int activos = 0;
    double sumaAsistencia = 0.0;
    int bajosAsistencia = 0;

    for (size_t i = 0; i < estudiantes_.size(); i++) {
        modelo::Estudiante& est = estudiantes_[i];
        if (!est.estaInscrito()) continue;

        activos++;
        double final = calcularFinal(static_cast<int>(i));
        suma += final;
        sumaAsistencia += est.getAsistencia();

        if (est.getAsistencia() < asistenciaMinima) bajosAsistencia++;
        if (final > maxNota) {
            maxNota = final;
            mejorAlumno = est.getNombre();
        }
        if (final < minNota) {
            minNota = final;
            peorAlumno = est.getNombre();
        }

        if (final >= notaMinima) {
            aprobados++;
        } else {
            reprobados++;
        }
    }

    if (activos == 0) {
        cout << "No hay estudiantes inscritos." << endl;
        return;
    }

    double promedio = suma / activos;
    double promedioAsistencia = sumaAsistencia / activos;

    double sumaDif = 0.0;
    for (const modelo::Estudiante& est : estudiantes_) {
        if (!est.estaInscrito()) continue;
        sumaDif += pow(est.getNotaFinal() - promedio, 2.0);
    }
    double desviacion = sqrt(sumaDif / activos);

    double notasOrdenadas[80];
    int k = 0;
    for (const modelo::Estudiante& est : estudiantes_) {
        if (!est.estaInscrito()) continue;
        notasOrdenadas[k++] = est.getNotaFinal();
    }

    for (int i = 0; i < k - 1; i++) {
        for (int j = 0; j < k - i - 1; j++) {
            if (notasOrdenadas[j] > notasOrdenadas[j + 1]) {
                double temp = notasOrdenadas[j];
                notasOrdenadas[j] = notasOrdenadas[j + 1];
                notasOrdenadas[j + 1] = temp;
            }
        }
    }

    double mediana = 0.0;
    if (k % 2 == 0) {
        mediana = (notasOrdenadas[k / 2 - 1] + notasOrdenadas[k / 2]) / 2.0;
    } else {
        mediana = notasOrdenadas[k / 2];
    }

    int contA = 0;
    int contB = 0;
    int contC = 0;
    int contD = 0;
    int contF = 0;

    for (const modelo::Estudiante& est : estudiantes_) {
        if (!est.estaInscrito()) continue;
        string letra = obtenerLetra(est.getNotaFinal());
        if (letra == "A") contA++;
        else if (letra == "B") contB++;
        else if (letra == "C") contC++;
        else if (letra == "D") contD++;
        else contF++;
    }

    double pctAprobados = (aprobados * 100.0) / activos;

    cout << "\n" << util::lineaSeparadora(60, '=') << endl;
    cout << "         ESTADISTICAS DEL CURSO" << endl;
    cout << "         " << util::obtenerFechaActual() << endl;
    cout << util::lineaSeparadora(60, '=') << endl;
    cout << "POBLACION:" << endl;
    cout << "  Total registrados:   " << estudiantes_.size() << endl;
    cout << "  Inscritos activos:   " << activos << endl;
    cout << "  Retirados:           " << estudiantes_.size() - activos << endl;
    cout << util::lineaSeparadora(60, '-') << endl;
    cout << "NOTAS:" << endl;
    cout << "  Promedio general:    " << util::formatoNota(promedio) << endl;
    cout << "  Mediana:             " << util::formatoNota(mediana) << endl;
    cout << "  Desviacion estandar: " << util::formatoNota(desviacion) << endl;
    cout << "  Nota mas alta:       " << mejorAlumno << " (" << util::formatoNota(maxNota) << ")" << endl;
    cout << "  Nota mas baja:       " << peorAlumno << " (" << util::formatoNota(minNota) << ")" << endl;
    cout << util::lineaSeparadora(60, '-') << endl;
    cout << "APROBACION:" << endl;
    cout << "  Aprobados:           " << aprobados << " (" << util::formatoNota(pctAprobados) << "%)"
              << endl;
    cout << "  Aprobacion: " << util::barraProgreso(pctAprobados, 30) << endl;
    cout << "  Reprobados:          " << reprobados << endl;
    cout << util::lineaSeparadora(60, '-') << endl;
    cout << "ASISTENCIA:" << endl;
    cout << "  Promedio asistencia: " << util::formatoNota(promedioAsistencia) << "%" << endl;
    cout << "  Debajo del minimo:   " << bajosAsistencia << " estudiantes" << endl;
    cout << util::lineaSeparadora(60, '-') << endl;
    cout << "DISTRIBUCION POR LETRA:" << endl;
    cout << "  A (90-100): " << contA << "  " << util::barraProgreso(contA * 100.0 / activos, 15) << endl;
    cout << "  B (80-89):  " << contB << "  " << util::barraProgreso(contB * 100.0 / activos, 15) << endl;
    cout << "  C (70-79):  " << contC << "  " << util::barraProgreso(contC * 100.0 / activos, 15) << endl;
    cout << "  D (60-69):  " << contD << "  " << util::barraProgreso(contD * 100.0 / activos, 15) << endl;
    cout << "  F (0-59):   " << contF << "  " << util::barraProgreso(contF * 100.0 / activos, 15) << endl;
    cout << util::lineaSeparadora(60, '=') << endl;

    registrarLog("Estadisticas del curso generadas");
}

void SistemaNotas::modificarPesos() {
    cout << "\n--- CONFIGURACION ACADEMICA ---" << endl;
    cout << "Pesos actuales -> P1: " << pesoP1 * 100 << "%, P2: " << pesoP2 * 100 << "%, P3: " << pesoP3 * 100
              << "%" << endl;

    cout << "Nuevo peso P1 (ej: 0.25 para 25%): ";
    cin >> pesoP1;
    cout << "Nuevo peso P2: ";
    cin >> pesoP2;
    cout << "Nuevo peso P3: ";
    cin >> pesoP3;

    double total = pesoP1 + pesoP2 + pesoP3;
    if (fabs(total - 1.0) > 0.01) {
        cout << "ADVERTENCIA: Los pesos suman " << total * 100 << "%, no 100%." << endl;
        cout << "Se normalizaran automaticamente." << endl;
        pesoP1 /= total;
        pesoP2 /= total;
        pesoP3 /= total;
    }

    cout << "Pesos actualizados: P1=" << pesoP1 * 100 << "%, P2=" << pesoP2 * 100 << "%, P3=" << pesoP3 * 100
              << "%" << endl;

    cout << "\nNota minima aprobatoria actual: " << notaMinima<< endl;
    notaMinima= validacion::validarEntradaDecimal("Nueva nota minima: ", 0, 100);

    cout << "Nota minima para tabla de honor actual: " << notaMinimaHonor << endl;
    notaMinimaHonor = validacion::validarEntradaDecimal("Nueva nota minima honor: ", 0, 100);

    cout << "Asistencia minima actual: " << asistenciaMinima<< "%" << endl;
    asistenciaMinima= validacion::validarEntradaDecimal("Nueva asistencia minima (%): ", 0, 100);

    cout << "Configuracion guardada." << endl;
    registrarLog("Configuracion academica modificada");
}

void SistemaNotas::tablaHonor() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes." << endl;
        return;
    }

    for (size_t i = 0; i < estudiantes_.size(); i++) {
        if (estudiantes_[i].estaInscrito()) {
            calcularFinal(static_cast<int>(i));
        }
    }

    int indicesHonor[80];
    int totalHonor = 0;

    for (size_t i = 0; i < estudiantes_.size(); i++) {
        const modelo::Estudiante& est = estudiantes_[i];
        if (!est.estaInscrito()) continue;
        if (est.getNotaFinal() >= notaMinimaHonor && est.getAsistencia() >= asistenciaMinima) {
            indicesHonor[totalHonor++] = static_cast<int>(i);
        }
    }

    if (totalHonor == 0) {
        cout << "No hay estudiantes que cumplan los requisitos para la tabla de honor." << endl;
        cout << "(Nota >= " << notaMinimaHonor << " y Asistencia >= " << asistenciaMinima<< "%)" << endl;
        return;
    }

    for (int i = 0; i < totalHonor - 1; i++) {
        for (int j = 0; j < totalHonor - i - 1; j++) {
            if (estudiantes_[indicesHonor[j]].getNotaFinal() < estudiantes_[indicesHonor[j + 1]].getNotaFinal()) {
                int temp = indicesHonor[j];
                indicesHonor[j] = indicesHonor[j + 1];
                indicesHonor[j + 1] = temp;
            }
        }
    }

    cout << "\n" << util::lineaSeparadora(75, '=') << endl;
    cout << "         TABLA DE HONOR" << endl;
    cout << "         (Nota >= " << notaMinimaHonor << " | Asistencia >= " << asistenciaMinima<< "%)"
              << endl;
    cout << util::lineaSeparadora(75, '=') << endl;
    cout << util::rellenarDerecha("POS", 5) << util::rellenarDerecha("NOMBRE", 25)
              << util::rellenarDerecha("MATRICULA", 12) << util::rellenarDerecha("CARRERA", 16)
              << util::rellenarDerecha("NOTA", 8) << util::rellenarDerecha("ASIST", 8) << endl;
    cout << util::lineaSeparadora(75, '-') << endl;

    for (int i = 0; i < totalHonor; i++) {
        const modelo::Estudiante& est = estudiantes_[indicesHonor[i]];
        string medalla;
        if (i == 0) medalla = " ***";
        else if (i == 1) medalla = " **";
        else if (i == 2) medalla = " *";

        cout << util::rellenarDerecha(to_string(i + 1), 5)
                  << util::rellenarDerecha(est.getNombre() + medalla, 25)
                  << util::rellenarDerecha(est.getMatricula(), 12)
                  << util::rellenarDerecha(est.getCarrera(), 16)
                  << util::rellenarDerecha(util::formatoNota(est.getNotaFinal()), 8)
                  << util::rellenarDerecha(util::formatoNota(est.getAsistencia()) + "%", 8) << endl;
    }

    cout << util::lineaSeparadora(75, '=') << endl;
    registrarLog("Tabla de honor generada con " + to_string(totalHonor) + " estudiantes");
}

void SistemaNotas::editarEstudiante() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes." << endl;
        return;
    }

    int num = validacion::validarEntradaEntera(
        "Numero de estudiante (1-" + to_string(estudiantes_.size()) + "): ", 1,
        static_cast<int>(estudiantes_.size()));
    num--;

    modelo::Estudiante& est = estudiantes_[num];

    cout << "\nEditando: " << est.getNombre() << " (" << est.getMatricula() << ")" << endl;
    cout << "1. Nombre (" << est.getNombre() << ")" << endl;
    cout << "2. Carrera (" << est.getCarrera() << ")" << endl;
    cout << "3. Semestre (" << est.getSemestre() << ")" << endl;
    cout << "4. Nota P1 (" << util::formatoNota(est.getNota1()) << ")" << endl;
    cout << "5. Nota P2 (" << util::formatoNota(est.getNota2()) << ")" << endl;
    cout << "6. Nota P3 (" << util::formatoNota(est.getNota3()) << ")" << endl;
    cout << "7. Asistencia (" << util::formatoNota(est.getAsistencia()) << "%)" << endl;
    cout << "8. Cancelar" << endl;

    int campo = validacion::validarEntradaEntera("Campo a editar: ", 1, 8);

    switch (campo) {
        case 1: {
            cout << "Nuevo nombre: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string nuevoNombre;
            getline(cin, nuevoNombre);
            nuevoNombre = util::recortarEspacios(nuevoNombre);

            if (validacion::validarNombre(nuevoNombre)) {
                registrarLog("Nombre cambiado: " + est.getNombre() + " -> " + nuevoNombre);
                est.setNombre(nuevoNombre);
                cout << "Nombre actualizado." << endl;
            } else {
                cout << "Nombre invalido." << endl;
            }
            break;
        }
        case 2: {
            cout << "Carreras: ";
            for (const string& carrera : carrerasValidas_) {
                cout << carrera << " ";
            }

            cout << "\nNueva carrera: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string nuevaCarrera;
            getline(cin, nuevaCarrera);
            nuevaCarrera = util::recortarEspacios(nuevaCarrera);

            if (validacion::validarCarrera(nuevaCarrera, carrerasValidas_)) {
                for (const string& carrera : carrerasValidas_) {
                    if (util::compararIgnorandoCase(nuevaCarrera, carrera)) {
                        nuevaCarrera = carrera;
                        break;
                    }
                }
                registrarLog("Carrera cambiada para " + est.getNombre());
                est.setCarrera(nuevaCarrera);
                cout << "Carrera actualizada." << endl;
            } else {
                cout << "Carrera no valida." << endl;
            }
            break;
        }
        case 3:
            est.setSemestre(validacion::validarEntradaEntera("Nuevo semestre (1-12): ", 1, 12));
            cout << "Semestre actualizado." << endl;
            break;
        case 4:
            est.setNota1(validacion::validarEntradaDecimal("Nueva nota P1 (0-100): ", 0, 100));
            cout << "Nota P1 actualizada." << endl;
            registrarLog("Nota P1 actualizada para " + est.getNombre());
            break;
        case 5:
            est.setNota2(validacion::validarEntradaDecimal("Nueva nota P2 (0-100): ", 0, 100));
            cout << "Nota P2 actualizada." << endl;
            registrarLog("Nota P2 actualizada para " + est.getNombre());
            break;
        case 6:
            est.setNota3(validacion::validarEntradaDecimal("Nueva nota P3 (0-100): ", 0, 100));
            cout << "Nota P3 actualizada." << endl;
            registrarLog("Nota P3 actualizada para " + est.getNombre());
            break;
        case 7:
            est.setAsistencia(validacion::validarEntradaDecimal("Nueva asistencia (0-100%): ", 0, 100));
            cout << "Asistencia actualizada." << endl;
            break;
        case 8:
            cout << "Edicion cancelada." << endl;
            return;
    }
}

void SistemaNotas::toggleInscripcion() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes." << endl;
        return;
    }

    int num = validacion::validarEntradaEntera(
        "Numero de estudiante (1-" + to_string(estudiantes_.size()) + "): ", 1,
        static_cast<int>(estudiantes_.size()));
    num--;

    modelo::Estudiante& est = estudiantes_[num];
    cout << est.getNombre() << " esta actualmente: " << (est.estaInscrito() ? "INSCRITO" : "RETIRADO")
              << endl;
    cout << "Desea " << (est.estaInscrito() ? "RETIRAR" : "REINSCRIBIR") << "? (s/n): ";

    char resp;
    cin >> resp;

    if (resp == 's' || resp == 'S') {
        est.setInscrito(!est.estaInscrito());
        string nuevoEstado = est.estaInscrito() ? "reinscrito" : "retirado";
        cout << "Estudiante " << nuevoEstado << "." << endl;
        registrarLog("Estudiante " + nuevoEstado + ": " + est.getNombre());
    }
}

void SistemaNotas::reportePorCarrera() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes." << endl;
        return;
    }

    cout << "\n" << util::lineaSeparadora(65, '=') << endl;
    cout << "         REPORTE POR CARRERA" << endl;
    cout << util::lineaSeparadora(65, '=') << endl;

    for (const string& carrera : carrerasValidas_) {
        int cantidad = 0;
        double sumaNotas = 0.0;
        double sumaAsistencia = 0.0;
        int aprobadosCarrera = 0;

        for (const modelo::Estudiante& est : estudiantes_) {
            if (!est.estaInscrito()) continue;
            if (util::compararIgnorandoCase(est.getCarrera(), carrera)) {
                cantidad++;
            }
        }

        if (cantidad == 0) continue;

        cout << "\n>> " << util::aMayusculas(carrera) << " (" << cantidad << " estudiantes)" << endl;
        cout << util::lineaSeparadora(60, '-') << endl;

        for (size_t i = 0; i < estudiantes_.size(); i++) {
            modelo::Estudiante& est = estudiantes_[i];
            if (!est.estaInscrito()) continue;
            if (!util::compararIgnorandoCase(est.getCarrera(), carrera)) continue;

            double final = calcularFinal(static_cast<int>(i));
            sumaNotas += final;
            sumaAsistencia += est.getAsistencia();
            if (final >= notaMinima) aprobadosCarrera++;

            cout << "  " << util::rellenarDerecha(est.getNombre(), 25) << " | Sem " << est.getSemestre()
                      << " | Final: " << util::rellenarDerecha(util::formatoNota(final), 7) << " ("
                      << obtenerLetra(final) << ")"
                      << " | Asist: " << util::formatoNota(est.getAsistencia()) << "%" << endl;
        }

        cout << "  " << util::lineaSeparadora(55, '.') << endl;
        cout << "  Promedio: " << util::formatoNota(sumaNotas / cantidad)
                  << " | Asist. promedio: " << util::formatoNota(sumaAsistencia / cantidad) << "%"
                  << " | Aprobacion: " << util::formatoNota(aprobadosCarrera * 100.0 / cantidad) << "%"
                  << endl;
    }

    cout << "\n" << util::lineaSeparadora(65, '=') << endl;
    registrarLog("Reporte por carrera generado");
}

void SistemaNotas::exportarNotas() {
    if (estudiantes_.empty()) {
        cout << "No hay datos para exportar." << endl;
        return;
    }

    string nombreArchivo = "notas_" + util::obtenerFechaActual() + ".txt";
    for (char& c : nombreArchivo) {
        if (c == '/') c = '-';
    }

    ofstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cout << "Error: No se pudo crear el archivo." << endl;
        return;
    }

    int aprobados = 0;
    int reprobados = 0;

    archivo << "REPORTE DE NOTAS - INSTITUTO TECNOLOGICO ABC" << endl;
    archivo << "Fecha: " << util::obtenerFechaActual() << " " << util::obtenerHoraActual() << endl;
    archivo << util::lineaSeparadora(90, '=') << endl;
    archivo << util::rellenarDerecha("NOMBRE", 25) << util::rellenarDerecha("MATRICULA", 12)
            << util::rellenarDerecha("CARRERA", 16) << util::rellenarDerecha("P1", 7)
            << util::rellenarDerecha("P2", 7) << util::rellenarDerecha("P3", 7)
            << util::rellenarDerecha("FINAL", 8) << util::rellenarDerecha("ESTADO", 12) << endl;
    archivo << util::lineaSeparadora(90, '-') << endl;

    for (size_t i = 0; i < estudiantes_.size(); i++) {
        modelo::Estudiante& est = estudiantes_[i];
        if (!est.estaInscrito()) continue;

        double final = calcularFinal(static_cast<int>(i));
        if (final >= notaMinima) {
            aprobados++;
        } else {
            reprobados++;
        }

        archivo << util::rellenarDerecha(est.getNombre(), 25) << util::rellenarDerecha(est.getMatricula(), 12)
                << util::rellenarDerecha(est.getCarrera(), 16)
                << util::rellenarDerecha(util::formatoNota(est.getNota1()), 7)
                << util::rellenarDerecha(util::formatoNota(est.getNota2()), 7)
                << util::rellenarDerecha(util::formatoNota(est.getNota3()), 7)
                << util::rellenarDerecha(util::formatoNota(final), 8)
                << util::rellenarDerecha(obtenerEstado(final), 12) << endl;
    }

    archivo << util::lineaSeparadora(90, '=') << endl;
    archivo << "Aprobados: " << aprobados << " | Reprobados: " << reprobados << endl;
    archivo.close();

    cout << "Notas exportadas a: " << nombreArchivo << endl;
    registrarLog("Notas exportadas a: " + nombreArchivo);
}

void SistemaNotas::estudiantesEnRiesgo() {
    if (estudiantes_.empty()) {
        cout << "No hay estudiantes." << endl;
        return;
    }

    cout << "\n" << util::lineaSeparadora(75, '=') << endl;
    cout << "         ESTUDIANTES EN RIESGO ACADEMICO" << endl;
    cout << util::lineaSeparadora(75, '=') << endl;

    int enRiesgo = 0;
    for (size_t i = 0; i < estudiantes_.size(); i++) {
        modelo::Estudiante& est = estudiantes_[i];
        if (!est.estaInscrito()) continue;

        if (estaEnRiesgo(static_cast<int>(i))) {
            double final = est.getNotaFinal();
            string razones;

            if (final < notaMinima) razones += "Nota baja";
            if (est.getAsistencia() < asistenciaMinima) {
                if (!razones.empty()) razones += ", ";
                razones += "Baja asistencia";
            }
            if (final >= 55 && final <= 65) {
                if (!razones.empty() && razones.find("Zona critica") == string::npos) razones += ", ";
                razones += "Zona critica (55-65)";
            }

            cout << "  " << util::rellenarDerecha(est.getNombre(), 25) << " | " << est.getMatricula()
                      << " | Final: " << util::formatoNota(final)
                      << " | Asist: " << util::formatoNota(est.getAsistencia()) << "%"
                      << " | Razon: " << razones << endl;
            enRiesgo++;
        }
    }

    if (enRiesgo == 0) {
        cout << "  No hay estudiantes en riesgo academico." << endl;
    } else {
        cout << util::lineaSeparadora(75, '-') << endl;
        cout << "  Total en riesgo: " << enRiesgo << " estudiantes" << endl;
    }

    cout << util::lineaSeparadora(75, '=') << endl;
    registrarLog("Consulta de estudiantes en riesgo: " + to_string(enRiesgo) + " encontrados");
}

void SistemaNotas::verHistorialBoletas() {
    if (historialBoletas.empty()) {
        cout << "No hay historial de boletas." << endl;
        return;
    }

    cout << "\n--- HISTORIAL DE BOLETAS GENERADAS ---" << endl;
    cout << util::rellenarDerecha("FECHA", 15) << util::rellenarDerecha("ESTUDIANTE", 25)
              << util::rellenarDerecha("NOTA", 10) << endl;
    cout << util::lineaSeparadora(50, '-') << endl;

    int inicio = 0;
    if (static_cast<int>(historialBoletas.size()) > 20) {
        inicio = static_cast<int>(historialBoletas.size()) - 20;
    }

    for (int i = inicio; i < static_cast<int>(historialBoletas.size()); i++) {
        const RegistroBoleta& registro = historialBoletas[i];
        cout << util::rellenarDerecha(registro.fecha, 15) << util::rellenarDerecha(registro.alumno, 25)
                  << util::rellenarDerecha(util::formatoNota(registro.nota), 10) << endl;
    }

    cout << util::lineaSeparadora(50, '-') << endl;
    cout << "Mostrando ultimos " << historialBoletas.size() - inicio << " de " << historialBoletas.size()
              << endl;
}

void SistemaNotas::verLog() {
    if (logEventos.empty()) {
        cout << "No hay eventos." << endl;
        return;
    }

    cout << "\n--- LOG DEL SISTEMA ---" << endl;
    int inicio = 0;
    if (static_cast<int>(logEventos.size()) > 30) {
        inicio = static_cast<int>(logEventos.size()) - 30;
    }

    for (int i = inicio; i < static_cast<int>(logEventos.size()); i++) {
        cout << logEventos[i] << endl;
    }

    cout << util::lineaSeparadora(50, '-') << endl;
    cout << "Mostrando ultimos " << logEventos.size() - inicio << " de " << logEventos.size()
              << " eventos." << endl;
}

void SistemaNotas::cargarDatosPrueba() {
    estudiantes_.clear();

    estudiantes_.push_back(modelo::Estudiante("Sofia Ramirez", "INGC-1001", "Ingenieria", 4, 85.0, 90.0, 88.0, 95.0,
                                              true));
    estudiantes_.push_back(modelo::Estudiante("Alejandro Vargas", "MEDC-2001", "Medicina", 6, 72.0, 65.0, 58.0,
                                              82.0, true));
    estudiantes_.push_back(modelo::Estudiante("Valentina Morales", "DERC-3001", "Derecho", 3, 92.0, 95.0, 97.0,
                                              98.0, true));
    estudiantes_.push_back(modelo::Estudiante("Miguel Angel Herrera", "INGC-1002", "Ingenieria", 4, 55.0, 60.0,
                                              62.0, 70.0, true));
    estudiantes_.push_back(modelo::Estudiante("Camila Andrea Rios", "PSIC-4001", "Psicologia", 2, 78.0, 82.0, 75.0,
                                              88.0, true));
    estudiantes_.push_back(modelo::Estudiante("Daniel Felipe Castro", "ADMC-5001", "Administracion", 5, 45.0, 50.0,
                                              40.0, 60.0, true));
    estudiantes_.push_back(modelo::Estudiante("Isabella Jimenez", "MEDC-2002", "Medicina", 6, 88.0, 91.0, 93.0,
                                              96.0, true));
    estudiantes_.push_back(modelo::Estudiante("Sebastian Acosta", "ARQC-6001", "Arquitectura", 1, 30.0, 25.0, 20.0,
                                              40.0, false));
    estudiantes_.push_back(modelo::Estudiante("Mariana Lopez Vega", "INGC-1003", "Ingenieria", 7, 63.0, 58.0, 61.0,
                                              73.0, true));
    estudiantes_.push_back(modelo::Estudiante("Andres Felipe Mora", "DERC-3002", "Derecho", 3, 70.0, 75.0, 80.0,
                                              90.0, true));
    estudiantes_.push_back(modelo::Estudiante("Paula Garcia Mendez", "PSIC-4002", "Psicologia", 2, 95.0, 92.0, 98.0,
                                              100.0, true));
    estudiantes_.push_back(modelo::Estudiante("Juan Pablo Ortiz", "ADMC-5002", "Administracion", 8, 60.0, 62.0, 65.0,
                                              78.0, true));

    for (size_t i = 0; i < estudiantes_.size(); i++) {
        calcularFinal(static_cast<int>(i));
    }

    registrarLog("Datos de prueba cargados: 12 estudiantes (1 retirado)");
}

void SistemaNotas::ejecutar() {
    registrarLog("Sistema de notas iniciado");

    int opcion;
    do {
        menu();
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Ingrese un numero valido." << endl;
            continue;
        }

        switch (opcion) {
            case 1:
                agregarEstudiante();
                break;
            case 2:
                verEstudiantes();
                break;
            case 3:
                calcularNotaIndividual();
                break;
            case 4:
                calcularTodas();
                break;
            case 5:
                buscarEstudiante();
                break;
            case 6:
                estadisticas();
                break;
            case 7:
                modificarPesos();
                break;
            case 8:
                tablaHonor();
                break;
            case 9:
                editarEstudiante();
                break;
            case 10:
                toggleInscripcion();
                break;
            case 11:
                reportePorCarrera();
                break;
            case 12:
                exportarNotas();
                break;
            case 13:
                estudiantesEnRiesgo();
                break;
            case 14:
                verHistorialBoletas();
                break;
            case 15:
                verLog();
                break;
            case 0:
                registrarLog("Sistema de notas cerrado");
                cout << "Hasta luego." << endl;
                break;
            default:
                cout << "Opcion invalida." << endl;
                break;
        }

        if (opcion != 0) {
            cout << "\nPresione Enter para continuar...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    } while (opcion != 0);
}

}  // namespace sistema
