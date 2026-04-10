#include "estudiante.hpp"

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

void Estudiante::setNota1(double nota1) { nota1 = nota1; }

void Estudiante::setNota2(double nota2) { nota2 = nota2; }

void Estudiante::setNota3(double nota3) { nota3 = nota3; }

void Estudiante::setNotaFinal(double notaFinal) { notaFinal = notaFinal; }

void Estudiante::setAsistencia(double asistencia) { asistencia = asistencia; }

void Estudiante::setInscrito(bool inscrito) { inscrito = inscrito; }

}  // namespace modelo
