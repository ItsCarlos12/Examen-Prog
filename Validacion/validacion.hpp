#ifndef VALIDACION_HPP
#define VALIDACION_HPP

#include <string>
#include <vector>

#include "../Estudiante/estudiante.hpp"

namespace validacion {

bool validarMatricula(const std::string& matricula);
bool validarMatriculaUnica(const std::string& matricula,
                           const std::vector<modelo::Estudiante>& estudiantes,
                           int excluirIdx = -1);
bool validarNota(double nota);
bool validarNombre(const std::string& nombre);
bool validarCarrera(const std::string& carrera, const std::vector<std::string>& carrerasValidas);
bool validarSemestre(int semestre);
bool validarAsistencia(double porcentaje);
bool normalizarPesos(double& peso1, double& peso2, double& peso3, double tolerancia = 0.01);
int validarEntradaEntera(const std::string& mensaje, int minimo, int maximo);
double validarEntradaDecimal(const std::string& mensaje, double minimo, double maximo);

}  // namespace validacion

#endif
