#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "ListaSimple.h"
using namespace std;

struct NodoJerarquia {
    int id;
    string nombre;
    
    NodoJerarquia() {
        id = 0;
        nombre = "";
    }

    NodoJerarquia(int pid, string pnombre) {
        id = pid;
        nombre = pnombre;
    }
};

template <typename T>
class Jerarquia
{
private:
    vector<T> nodos;
    vector<ListaSimple<int>> adyacencia;
public:
    Jerarquia() {

    }
    ~Jerarquia() {

    }

    int cantidadNodos() const {
        return (int)nodos.size();
    }

    void agregarNodo(T valor) {
        nodos.push_back(valor);
        adyacencia.push_back(ListaSimple<int>());
    }
    int buscarIndice(int pid) const {
        for (int i = 0; i < cantidadNodos(); i++) {
            if (nodos[i].id == pid) {
                return i;
            }
        }
        return -1;
    }
    void agregarArista(int origen, int destino) {
        if (origen < 0 || destino < 0 || origen >= cantidadNodos() ||
            destino >= cantidadNodos() || origen == destino) {
            return;
        }
        adyacencia[origen].insertarFinal(destino);
    }
    void mostrarGrafo() {
        for (int i = 0; i < cantidadNodos(); i++) {
            cout << "\n[" << i << "] "
                << nodos[i].id << " --> ";
            ListaSimple<int>::Nodo* actual = adyacencia[i].gethead();
            while (actual != nullptr) {
                cout << actual->dato << " ";
                actual = actual->sig;
            }
            cout << endl;
        }
    }
    // Calcular el grado de TODOS los vertices y los "retorna" en vector grados
    void obtenerGrados(vector<int>& grados) const {
        grados.clear();
        for (int i = 0; i < cantidadNodos(); i++) {
            int grado = 0;
            ListaSimple<int>::Nodo* actual = adyacencia[i].gethead();
            while (actual != nullptr) {
                grado++;
                actual = actual->sig;
            }
            grados.push_back(grado);
        }
    }
    // Calcula y "retorna" el vector de adyacencias de 1 indice (padre)
    void obtenerAdyacentes(int indice, vector<int>& hijos) const {
        hijos.clear();

        if (indice < 0 || indice >= cantidadNodos())
            return;

        ListaSimple<int>::Nodo* actual =
            adyacencia[indice].gethead();

        while (actual != nullptr) {
            hijos.push_back(actual->dato);
            actual = actual->sig;
        }
    }
    T obtenerNodo(int indice) const {
        if (indice < 0 || indice >= cantidadNodos()) {
            return T();
        }
        return nodos[indice];
    }
};