#pragma once
#include <string>
#include <iostream>
#include "Usuario.h"
#include "Progreso.h" // Cambiar despues de implementar ProgresoHashTable
using namespace std;

class Estudiante : public Usuario
{
private:
    int idProfesor;
    int idCurso;

    double progreso; // Cambiar despues de implementar ProgresoHashTable

public:
    Estudiante() : Usuario() {
        idProfesor = 0;
        idCurso = 0;
        id = 0;
        tipo = 2;
        nombre = "";
        apellido = "";
        correo = "";
        contrasena = "";
        progreso = 0.0; // Cambiar despues de implementar ProgresoHashTable
    }

    Estudiante(int pid, string pnombre, string papellido, string pcorreo, string pcontrasena, int pidProfesor, int pidCurso, double progresoCurso = 0.0) // Cambiar despues de implementar ProgresoHashTable
        : Usuario(pid, 2, pnombre, papellido, pcorreo, pcontrasena) {

        idProfesor = pidProfesor;
        idCurso = pidCurso;
        id = pid;
        tipo = 2;
        nombre = pnombre;
        apellido = papellido;
        correo = pcorreo;
        contrasena = pcontrasena;
        progreso = progresoCurso;
    }

    // Getters
    int getIdProfesor() { return idProfesor; }
    int getIdCurso() { return idCurso; }
    double getProgreso() { return progreso; }  // Cambiar despues de implementar ProgresoHashTable

    // Setters
    void setIdProfesor(int pidProfesor) { idProfesor = pidProfesor; }
    void setIdCurso(int pidCurso) { idCurso = pidCurso; }
    void setProgreso(double pporgreso) { progreso = pporgreso; }

    // Metodos
    void mostrarEstudiante() {
        cout << "\n=== Informacion del estudiante ===\n";
        cout << "ID: " << id << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Apellido: " << apellido << endl;
        cout << "Correo electronico: " << correo << endl;
        cout << "Progreso curso: " << progreso << "%" << endl;
    }
};
