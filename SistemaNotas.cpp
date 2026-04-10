#include "Sistema/sistema_notas.hpp"

int main() {
    sistema::SistemaNotas sistema;
    sistema.cargarDatosPrueba();
    sistema.ejecutar();
    return 0;
}
