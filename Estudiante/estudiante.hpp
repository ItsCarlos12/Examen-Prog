#ifndef ESTUDIANTE_HPP
#define ESTUDIANTE_HPP

#include <string>

using namespace std;

namespace modelo {
    
    class Estudiante {
        private:
            string nombre;
            string matricula;
            string carrera;
            int semestre;
            double nota1;
            double nota2;
            double nota3;
            double notaFinal;
            double asistencia;
            bool inscrito;
            
        public:
    Estudiante();
    Estudiante(const string& nombre,
               const string& matricula,
               const string& carrera,
               int semestre,
               double nota1,
               double nota2,
               double nota3,
               double asistencia,
               bool inscrito = true);
               


    //getters
    const string& getNombre() const;
    const string& getMatricula() const;
    const string& getCarrera() const;
    int getSemestre() const;
    double getNota1() const;
    double getNota2() const;
    double getNota3() const;
    double getNotaFinal() const;
    double getAsistencia() const;
    bool estaInscrito() const;

    //setters
    void setNombre(const string& nombre);
    void setMatricula(const string& matricula);
    void setCarrera(const string& carrera);
    void setSemestre(int semestre);
    void setNota1(double nota1);
    void setNota2(double nota2);
    void setNota3(double nota3);
    void setNotaFinal(double notaFinal);
    void setAsistencia(double asistencia);
    void setInscrito(bool inscrito);

};

}  // namespace modelo

#endif

