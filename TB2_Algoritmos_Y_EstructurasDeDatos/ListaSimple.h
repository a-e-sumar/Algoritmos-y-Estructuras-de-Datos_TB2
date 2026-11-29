#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

template <typename T>
class ListaSimple {

public:
    struct Nodo {
        T dato;
        Nodo* sig;

        Nodo(T valor) {
            dato = valor;
            sig = nullptr;
        }
    };

private:
    Nodo* head;
    Nodo* tail;

public:
    ListaSimple() {
        head = nullptr;
        tail = nullptr;
    }

    // Constructor de copia
    ListaSimple(const ListaSimple<T>& otra) {
        head = nullptr;
        tail = nullptr;
        Nodo* actual = otra.head;
        while (actual != nullptr) {
            insertarFinal(actual->dato);
            actual = actual->sig;
        }
    }

    // Operador de asignación
    ListaSimple<T>& operator=(const ListaSimple<T>& otra) {
        if (this != &otra) {
            limpiar();
            Nodo* actual = otra.head;
            while (actual != nullptr) {
                insertarFinal(actual->dato);
                actual = actual->sig;
            }
        }
        return *this;
    }

    void insertarFinal(T valor) {
        Nodo* nuevo = new Nodo(valor);
        if (head == nullptr) {
            head = nuevo;
            tail = nuevo;
        }
        else {
            tail->sig = nuevo;
            tail = nuevo;
        }
    }

    Nodo* gethead() const {
        return head;
    }

    bool estaVacia() const {
        return head == nullptr;
    }

    void limpiar() {
        Nodo* actual = head;
        while (actual != nullptr) {
            Nodo* temporal = actual;
            actual = actual->sig;
            delete temporal;
        }
        head = nullptr;
        tail = nullptr;
    }

    void recorrer() const {
        Nodo* actual = head;
        while (actual != nullptr) {
            cout << actual->dato << " ";
            actual = actual->sig;
        }
    }

    ~ListaSimple() {
        limpiar();
    }
};
