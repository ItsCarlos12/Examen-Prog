#include "estudiante.hpp"

#include "../Utilidades/utilidades.hpp"

namespace modelo {

Estudiante::Estudiante()
		: nombre(""),
			matricula(""),
			carrera(""),
			semestre(1),
			nota1(0.0),
			nota2(0.0),
			nota3(0.0),
			notaFinal(0.0),
			asistencia(0.0),
			inscrito(true) {}

Estudiante::Estudiante(const std::string& nombre,
											 const std::string& matricula,
											 const std::string& carrera,
											 int semestre,
											 double nota1,
											 double nota2,
											 double nota3,
											 double asistencia,
											 bool inscrito)
		: nombre(nombre),
			matricula(matricula),
			carrera(carrera),
			semestre(semestre),
			nota1(nota1),
			nota2(nota2),
			nota3(nota3),
			notaFinal(0.0),
			asistencia(asistencia),
			inscrito(inscrito) {}

const std::string& Estudiante::getNombre() const { return nombre; }

const std::string& Estudiante::getMatricula() const { return matricula; }

const std::string& Estudiante::getCarrera() const { return carrera; }

int Estudiante::getSemestre() const { return semestre; }

double Estudiante::getNota1() const { return nota1; }

double Estudiante::getNota2() const { return nota2; }

double Estudiante::getNota3() const { return nota3; }

double Estudiante::getNotaFinal() const { return notaFinal; }

double Estudiante::getAsistencia() const { return asistencia; }

bool Estudiante::estaInscrito() const { return inscrito; }

void Estudiante::setNombre(const std::string& nombre) { this->nombre = nombre; }

void Estudiante::setMatricula(const std::string& matricula) { this->matricula = matricula; }

void Estudiante::setCarrera(const std::string& carrera) { this->carrera = carrera; }

void Estudiante::setSemestre(int semestre) { this->semestre = semestre; }

void Estudiante::setNota1(double nota1) { this->nota1 = nota1; }

void Estudiante::setNota2(double nota2) { this->nota2 = nota2; }

void Estudiante::setNota3(double nota3) { this->nota3 = nota3; }

void Estudiante::setNotaFinal(double notaFinal) { this->notaFinal = notaFinal; }

void Estudiante::setAsistencia(double asistencia) { this->asistencia = asistencia; }

void Estudiante::setInscrito(bool inscrito) { this->inscrito = inscrito; }

double Estudiante::calcularNotaFinal(double peso1, double peso2, double peso3) {
	double calculada = nota1 * peso1 + nota2 * peso2 + nota3 * peso3;
	notaFinal = util::redondear(calculada, 2);
	return notaFinal;
}

std::string Estudiante::obtenerLetra() const {
	if (notaFinal >= 90.0) return "A";
	if (notaFinal >= 80.0) return "B";
	if (notaFinal >= 70.0) return "C";
	if (notaFinal >= 60.0) return "D";
	return "F";
}

std::string Estudiante::obtenerEstado(double notaMinima) const {
	if (notaFinal >= notaMinima) return "APROBADO";
	return "REPROBADO";
}

std::string Estudiante::obtenerEstadoAsistencia(double asistenciaMinima) const {
	if (asistencia >= asistenciaMinima) return "Cumple";
	return "NO CUMPLE";
}

bool Estudiante::estaAprobado(double notaMinima) const { return notaFinal >= notaMinima; }

bool Estudiante::cumpleAsistencia(double asistenciaMinima) const {
	return asistencia >= asistenciaMinima;
}

bool Estudiante::cumpleTablaHonor(double notaMinimaHonor, double asistenciaMinima) const {
	return estaAprobado(notaMinimaHonor) && cumpleAsistencia(asistenciaMinima);
}

bool Estudiante::estaEnRiesgoAcademico(double notaMinima, double asistenciaMinima) const {
	if (notaFinal >= 55.0 && notaFinal <= 65.0) return true;
	if (asistencia < asistenciaMinima && notaFinal < 70.0) return true;
	if (notaFinal < notaMinima) return true;
	return false;
}

std::string Estudiante::obtenerRazonesRiesgo(double notaMinima, double asistenciaMinima) const {
	std::string razones;

	if (notaFinal < notaMinima) {
		razones += "Nota baja";
	}

	if (!cumpleAsistencia(asistenciaMinima)) {
		if (!razones.empty()) razones += ", ";
		razones += "Baja asistencia";
	}

	if (notaFinal >= 55.0 && notaFinal <= 65.0) {
		if (!razones.empty()) razones += ", ";
		razones += "Zona critica (55-65)";
	}

	if (razones.empty()) razones = "Sin riesgo";
	return razones;
}

}  // namespace modelo
