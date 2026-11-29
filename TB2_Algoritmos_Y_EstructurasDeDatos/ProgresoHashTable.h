#pragma once
#include <iostream>
#include "Progreso.h"
using namespace std;

const int TAM_PROGRESOS = 4507;

const int PROGRESO_VACIA = 0;
const int PROGRESO_OCUPADO = 1;
const int PROGRESO_ELIMINADO = 2;

struct HashProgreso {
    Progreso dato;
    int estado;

    HashProgreso() {
        estado = PROGRESO_VACIA;
    }
};

class ProgresoHashTable
{
private:
    HashProgreso tabla[TAM_PROGRESOS];
    int cantidad;
    int colisiones;

    int funcionHash(int clave) {
        return clave % TAM_PROGRESOS;
    }

    int funcionHash2(int clave) {
        return 1 + (clave % (TAM_PROGRESOS - 1));
    }

    int calcularPosicion(int hashInicial, int salto, int intento) {
        return (hashInicial + intento * salto) % TAM_PROGRESOS;
    }

public:
    ProgresoHashTable() {
        cantidad = 0;
        colisiones = 0;
    }

    ~ProgresoHashTable() {}

    // Getters
    int getCantidad() {
        return cantidad;
    }

    int getColisiones() {
        return colisiones;
    }

    int getCapacidad() {
        return TAM_PROGRESOS;
    }

    // Insertar un progreso
    bool insertar(Progreso dato) {
        int clave = dato.getIdEstudiante();

        if (cantidad >= TAM_PROGRESOS) {
            cout << "ERROR: La tabla de progresos esta llena\n";
            return false;
        }

        if (duplicado(clave)) {
            cout << "ERROR: Ya existe el progreso del estudiante "
                << clave << "\n";
            return false;
        }

        int hashInicial = funcionHash(clave);
        int salto = funcionHash2(clave);

        for (int i = 0; i < TAM_PROGRESOS; i++) {
            int posicion = calcularPosicion(hashInicial, salto, i);

            if (tabla[posicion].estado == PROGRESO_VACIA ||
                tabla[posicion].estado == PROGRESO_ELIMINADO) {

                tabla[posicion].dato = dato;
                tabla[posicion].estado = PROGRESO_OCUPADO;
                cantidad++;
                return true;
            }

            colisiones++;
        }

        return false;
    }

    // Buscar la posicion de un estudiante
    int buscar(int clave) {
        int hashInicial = funcionHash(clave);
        int salto = funcionHash2(clave);

        for (int i = 0; i < TAM_PROGRESOS; i++) {
            int posicion = calcularPosicion(hashInicial, salto, i);

            if (tabla[posicion].estado == PROGRESO_VACIA)
                return -1;

            if (tabla[posicion].estado == PROGRESO_OCUPADO &&
                tabla[posicion].dato.getIdEstudiante() == clave) {

                return posicion;
            }
        }

        return -1;
    }

    // Obtener el objeto Progreso por ID de estudiante
    Progreso* getProgreso(int clave) {
        int posicion = buscar(clave);

        if (posicion == -1)
            return nullptr;

        return &tabla[posicion].dato;
    }

    bool duplicado(int clave) {
        return buscar(clave) != -1;
    }

    // Eliminar un progreso
    bool eliminar(int clave) {
        int posicion = buscar(clave);

        if (posicion == -1)
            return false;

        tabla[posicion].estado = PROGRESO_ELIMINADO;
        cantidad--;
        return true;
    }

    void mostrar() {
        cout << "\n=== Tabla Hash de Progresos ===\n";
        cout << "Posicion\tEstado\tID Estudiante\tProgreso\n";

        for (int i = 0; i < TAM_PROGRESOS; i++) {
            cout << i << "\t";

            if (tabla[i].estado == PROGRESO_OCUPADO) {
                cout << "Ocupado\t";
                cout << tabla[i].dato.getIdEstudiante() << "\t\t";
                cout << tabla[i].dato.getProgresoCurso() << "%\n";
            }
            else if (tabla[i].estado == PROGRESO_ELIMINADO) {
                cout << "Eliminado\n";
            }
            else {
                cout << "Vacio\n";
            }
        }
    }
};
