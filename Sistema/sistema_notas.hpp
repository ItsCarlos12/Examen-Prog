#ifndef SISTEMA_NOTAS_HPP
#define SISTEMA_NOTAS_HPP

#include <string>
#include <vector>

#include "../Estudiante/estudiante.hpp"

using namespace std;

namespace sistema {

class SistemaNotas {
public:
    SistemaNotas();
    void cargarDatosPrueba();
    void ejecutar();

private:
    struct RegistroBoleta {
        string alumno;
        string fecha;
        double nota;
    };

    static const int MAX_ESTUDIANTES = 80;
    static const int MAX_LOG = 500;
    static const int MAX_HISTORIAL = 300;

    vector<modelo::Estudiante> estudiantes_;
    vector<string> carrerasValidas_;

    double pesoP1;
    double pesoP2;
    double pesoP3;
    double notaMinima;
    double notaMinimaHonor;
    double asistenciaMinima;

    int aprobados;
    int reprobados;

    vector<string> logEventos;
    vector<RegistroBoleta> historialBoletas;

    void menu() const;
    void registrarLog(const string& evento);

    double calcularFinal(int idx);
    string obtenerLetra(double nota) const;
    string obtenerEstado(double nota) const;
    string obtenerEstadoAsistencia(double asistencia) const;
    bool estaEnRiesgo(int idx);

    void agregarEstudiante();
    void verEstudiantes();
    void calcularNotaIndividual();
    void calcularTodas();
    void buscarEstudiante();
    void estadisticas();
    void modificarPesos();
    void tablaHonor();
    void editarEstudiante();
    void toggleInscripcion();
    void reportePorCarrera();
    void exportarNotas();
    void estudiantesEnRiesgo();
    void verHistorialBoletas();
    void verLog();
};

}  // namespace sistema

#endif
