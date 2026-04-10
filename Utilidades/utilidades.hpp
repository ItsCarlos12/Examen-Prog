#ifndef UTILIDADES_HPP
#define UTILIDADES_HPP

#include <string>
#include <vector>

using namespace std;

namespace util {

string obtenerFechaActual();
string obtenerHoraActual();
string aMayusculas(const string& texto);
string aMinusculas(const string& texto);
string recortarEspacios(const string& texto);
string rellenarDerecha(const string& texto, int largo, char relleno = ' ');
string rellenarIzquierda(const string& texto, int largo, char relleno = ' ');
double redondear(double valor, int decimales);
string lineaSeparadora(int largo, char caracter = '-');
bool compararIgnorandoCase(const string& a, const string& b);
bool contieneTexto(const string& texto, const string& busqueda);
string formatoNota(double nota);
string barraProgreso(double porcentaje, int largo = 20);
double calcularPromedio(const vector<double>& valores);
double calcularMediana(vector<double> valores);
double calcularDesviacionEstandar(const vector<double>& valores, double media);

}  // namespace util

#endif
