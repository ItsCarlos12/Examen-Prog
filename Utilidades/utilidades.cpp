#include "utilidades.hpp"

#include <cmath>
#include <ctime>
#include <algorithm>

using namespace std;

namespace util {

string obtenerFechaActual() {
    time_t ahora = time(nullptr);
    tm* ltm = localtime(&ahora);
    string fecha;

    int dia = ltm->tm_mday;
    int mes = 1 + ltm->tm_mon;
    int anio = 1900 + ltm->tm_year;

    if (dia < 10) fecha += "0";
    fecha += to_string(dia) + "/";
    if (mes < 10) fecha += "0";
    fecha += to_string(mes) + "/";
    fecha += to_string(anio);
    return fecha;
}

string obtenerHoraActual() {
    time_t ahora = time(nullptr);
    tm* ltm = localtime(&ahora);
    string hora;

    if (ltm->tm_hour < 10) hora += "0";
    hora += to_string(ltm->tm_hour) + ":";
    if (ltm->tm_min < 10) hora += "0";
    hora += to_string(ltm->tm_min) + ":";
    if (ltm->tm_sec < 10) hora += "0";
    hora += to_string(ltm->tm_sec);

    return hora;
}

string aMayusculas(const string& texto) {
    string resultado;
    for (char c : texto) {
        if (c >= 'a' && c <= 'z') {
            resultado += static_cast<char>(c - 32);
        } else {
            resultado += c;
        }
    }
    return resultado;
}

string aMinusculas(const string& texto) {
    string resultado;
    for (char c : texto) {
        if (c >= 'A' && c <= 'Z') {
            resultado += static_cast<char>(c + 32);
        } else {
            resultado += c;
        }
    }
    return resultado;
}

string recortarEspacios(const string& texto) {
    int inicio = 0;
    int fin = static_cast<int>(texto.length()) - 1;

    while (inicio <= fin && texto[inicio] == ' ') inicio++;
    while (fin >= inicio && texto[fin] == ' ') fin--;

    string resultado;
    for (int i = inicio; i <= fin; i++) {
        resultado += texto[i];
    }
    return resultado;
}

string rellenarDerecha(const string& texto, int largo, char relleno) {
    string resultado = texto;
    while (static_cast<int>(resultado.length()) < largo) {
        resultado += relleno;
    }
    return resultado;
}

string rellenarIzquierda(const string& texto, int largo, char relleno) {
    string resultado = texto;
    while (static_cast<int>(resultado.length()) < largo) {
        resultado = relleno + resultado;
    }
    return resultado;
}

double redondear(double valor, int decimales) {
    double factor = pow(10.0, decimales);
    return round(valor * factor) / factor;
}

string lineaSeparadora(int largo, char caracter) {
    string linea;
    for (int i = 0; i < largo; i++) {
        linea += caracter;
    }
    return linea;
}

bool compararIgnorandoCase(const string& a, const string& b) {
    if (a.length() != b.length()) return false;
    for (size_t i = 0; i < a.length(); i++) {
        char ca = a[i];
        char cb = b[i];
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return false;
    }
    return true;
}

bool contieneTexto(const string& texto, const string& busqueda) {
    string textoMin = aMinusculas(texto);
    string busqMin = aMinusculas(busqueda);

    if (busqMin.empty()) return true;
    if (busqMin.length() > textoMin.length()) return false;

    for (size_t i = 0; i <= textoMin.length() - busqMin.length(); i++) {
        bool encontrado = true;
        for (size_t j = 0; j < busqMin.length(); j++) {
            if (textoMin[i + j] != busqMin[j]) {
                encontrado = false;
                break;
            }
        }
        if (encontrado) return true;
    }

    return false;
}

string formatoNota(double nota) {
    string resultado = to_string(redondear(nota, 2));
    int puntoPos = -1;
    for (int i = 0; i < static_cast<int>(resultado.length()); i++) {
        if (resultado[i] == '.') {
            puntoPos = i;
            break;
        }
    }

    if (puntoPos >= 0 && static_cast<int>(resultado.length()) > puntoPos + 3) {
        resultado = resultado.substr(0, puntoPos + 3);
    }

    return resultado;
}

string barraProgreso(double porcentaje, int largo) {
    int llenos = static_cast<int>(porcentaje / 100.0 * largo);
    if (llenos > largo) llenos = largo;
    if (llenos < 0) llenos = 0;

    string barra = "[";
    for (int i = 0; i < largo; i++) {
        if (i < llenos) {
            barra += "#";
        } else {
            barra += ".";
        }
    }
    barra += "] " + formatoNota(porcentaje) + "%";
    return barra;
}

double calcularPromedio(const vector<double>& valores) {
    if (valores.empty()) return 0.0;

    double suma = 0.0;
    for (double valor : valores) {
        suma += valor;
    }

    return suma / static_cast<double>(valores.size());
}

double calcularMediana(vector<double> valores) {
    if (valores.empty()) return 0.0;

    sort(valores.begin(), valores.end());
    size_t n = valores.size();

    if (n % 2 == 0) {
        return (valores[n / 2 - 1] + valores[n / 2]) / 2.0;
    }
    return valores[n / 2];
}

double calcularDesviacionEstandar(const vector<double>& valores, double media) {
    if (valores.empty()) return 0.0;

    double sumaDif = 0.0;
    for (double valor : valores) {
        double dif = valor - media;
        sumaDif += dif * dif;
    }

    return sqrt(sumaDif / static_cast<double>(valores.size()));
}

}  // namespace util
