#include "validacion.hpp"

#include <cmath>
#include <iostream>
#include <limits>

#include "../Utilidades/utilidades.hpp"

namespace validacion {

bool validarMatricula(const std::string& matricula) {
    if (matricula.length() != 9) return false;
    if (matricula[4] != '-') return false;

    for (int i = 0; i < 4; i++) {
        if (!((matricula[i] >= 'A' && matricula[i] <= 'Z') ||
              (matricula[i] >= 'a' && matricula[i] <= 'z'))) {
            return false;
        }
    }

    for (int i = 5; i < 9; i++) {
        if (matricula[i] < '0' || matricula[i] > '9') return false;
    }

    return true;
}

bool validarMatriculaUnica(const std::string& matricula,
                           const std::vector<modelo::Estudiante>& estudiantes,
                           int excluirIdx) {
    std::string matriculaMayus = util::aMayusculas(matricula);

    for (size_t i = 0; i < estudiantes.size(); i++) {
        if (static_cast<int>(i) == excluirIdx) continue;
        if (util::aMayusculas(estudiantes[i].getMatricula()) == matriculaMayus) {
            return false;
        }
    }

    return true;
}

bool validarNota(double nota) { return nota >= 0.0 && nota <= 100.0; }

bool validarNombre(const std::string& nombre) {
    if (nombre.length() < 3 || nombre.length() > 60) return false;

    for (char c : nombre) {
        bool valido = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ' || c == '\'' || c == '-';
        if (static_cast<unsigned char>(c) > 127) valido = true;
        if (!valido) return false;
    }

    return true;
}

bool validarCarrera(const std::string& carrera, const std::vector<std::string>& carrerasValidas) {
    for (const std::string& actual : carrerasValidas) {
        if (util::compararIgnorandoCase(carrera, actual)) return true;
    }
    return false;
}

bool validarSemestre(int semestre) { return semestre >= 1 && semestre <= 12; }

bool validarAsistencia(double porcentaje) { return porcentaje >= 0.0 && porcentaje <= 100.0; }

bool normalizarPesos(double& peso1, double& peso2, double& peso3, double tolerancia) {
    double total = peso1 + peso2 + peso3;
    if (std::fabs(total - 1.0) <= tolerancia) {
        return false;
    }

    if (std::fabs(total) < 1e-9) {
        peso1 = 0.33;
        peso2 = 0.33;
        peso3 = 0.34;
        return true;
    }

    peso1 /= total;
    peso2 /= total;
    peso3 /= total;
    return true;
}

int validarEntradaEntera(const std::string& mensaje, int minimo, int maximo) {
    int valor;
    bool valido = false;

    do {
        std::cout << mensaje;
        std::cin >> valor;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error: Ingrese un numero valido." << std::endl;
        } else if (valor < minimo || valor > maximo) {
            std::cout << "Error: El valor debe estar entre " << minimo << " y " << maximo << "." << std::endl;
        } else {
            valido = true;
        }
    } while (!valido);

    return valor;
}

double validarEntradaDecimal(const std::string& mensaje, double minimo, double maximo) {
    double valor;
    bool valido = false;

    do {
        std::cout << mensaje;
        std::cin >> valor;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error: Ingrese un numero valido." << std::endl;
        } else if (valor < minimo || valor > maximo) {
            std::cout << "Error: El valor debe estar entre " << minimo << " y " << maximo << "." << std::endl;
        } else {
            valido = true;
        }
    } while (!valido);

    return valor;
}

}  // namespace validacion
