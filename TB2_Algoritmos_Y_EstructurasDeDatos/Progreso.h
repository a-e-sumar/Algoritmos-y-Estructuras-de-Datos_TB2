#pragma once
#include <string>
#include <iostream>
#include <vector>
using namespace std;

#include "HistorialEjercicio.h"
#include "HistorialEvaluacion.h"
#include "JerarquiaCursoGrafo.h"

struct ProgresoLeccion {
	int id;
	int idx;
	double progreso = 0;
	int totalEjercicios = 4;
	vector<int> idsEjercicios;
};

struct ProgresoModulo {
	int id;
	int idx;
	double progreso = 0;
	int totalLecciones = 0;
	vector<ProgresoLeccion> progresoLecciones;
};

class Progreso
{
private:
	int idEstudiante;
	int idCurso;
	double progresoCurso;
	vector<ProgresoModulo> progresoModulos; //adentro esta progresoLecciones

	vector<int> cantidad;
	int idxCurso;

	HistorialEjercicio historialEjercicios;
	HistorialEvaluacion historialEvaluaciones;

public:
	Progreso() {
		idEstudiante = 0;
		idCurso = 0;
		progresoCurso = 0;
		idxCurso = -1;
	}

	Progreso(int pidEstudiante, int pidCurso, const Jerarquia<NodoJerarquia>& jerarquia) {
		idEstudiante = pidEstudiante;
		idCurso = pidCurso;
		progresoCurso = 0;
		idxCurso = -1;
		jerarquia.obtenerGrados(cantidad);
		calcularVectores(jerarquia);
		actualizarProgreso();
	}
	~Progreso() {

	}

	// Getters
	int getIdEstudiante() { return idEstudiante; }
	int getIdCurso() { return idCurso; }
	double getProgresoCurso() { return progresoCurso; }
	int getIndiceModulo(int pid) {
		for (int i = 0; i < progresoModulos.size(); i++)
		{
			if (progresoModulos[i].id == pid) return i;
		}
		return -1;
	}
	int getIndiceLeccion(int idModulo, int idLeccion) {
		int index = getIndiceModulo(idModulo);
		if (index == -1) return -1;
		for (int i = 0; i < progresoModulos[index].progresoLecciones.size(); i++)
		{
			if (progresoModulos[index].progresoLecciones[i].id == idLeccion) return i;
		}
		return -1;
	}
	double getProgresoModulo(int idModulo) {
		int idx = getIndiceModulo(idModulo);
		if (idx == -1) return 0.0;
		return progresoModulos[idx].progreso;
	}
	double getProgresoLeccion(int idModulo, int idLeccion) {
		int idxM = getIndiceModulo(idModulo);
		if (idxM == -1) return 0.0;
		int idxL = getIndiceLeccion(idModulo, idLeccion);
		if (idxL == -1) return 0.0;
		return progresoModulos[idxM].progresoLecciones[idxL].progreso;
	}
	HistorialEjercicio& getHistorialEjercicios() { return historialEjercicios; }
	HistorialEvaluacion& getHistorialEvaluaciones() { return historialEvaluaciones; }

	// Metodos
	bool registrarEjercicio(int idEjercicio) {
		bool registrado = historialEjercicios.agregar(idEjercicio);

		if (registrado) {
			actualizarProgreso();
		}

		return registrado;
	}
	bool registrarEvaluacion(int idEvaluacion, int intentos = 1) { return historialEvaluaciones.registrar(idEvaluacion, intentos); }
	void mostrar() {
		cout << "\n=== Progreso del curso ===\n";
		cout << "ID Estudiante: " << idEstudiante << endl << endl;
		cout << "ID Curso: " << idCurso << "\t\tProgreso Curso: " << progresoCurso << "%" << "\tCantidad de Modulos: " << progresoModulos.size() << endl << endl;

		for (int i = 0; i < progresoModulos.size(); i++) {
			ProgresoModulo& modulo = progresoModulos[i];
			cout << " - Modulo ID: " << modulo.id << "\tProgreso: " << modulo.progreso << "%\tTotal Lecciones: " << modulo.totalLecciones << endl;

			for (int j = 0; j < modulo.progresoLecciones.size(); j++) {
				ProgresoLeccion& leccion = modulo.progresoLecciones[j];
				cout << "\t- Leccion ID: " << leccion.id << "\tProgreso: " << leccion.progreso << "%" << endl;
			}
			cout << endl;
		}
	}

	void calcularVectores(const Jerarquia<NodoJerarquia>& jerarquia) {
		progresoModulos.clear();

		idxCurso = jerarquia.buscarIndice(idCurso);
		if (idxCurso == -1) return;

		vector<int> indicesModulos;
		jerarquia.obtenerAdyacentes(idxCurso, indicesModulos);

		for (int i = 0; i < (int)indicesModulos.size(); i++) {
			NodoJerarquia nodoModulo = jerarquia.obtenerNodo(indicesModulos[i]);
			ProgresoModulo newModulo;
			newModulo.idx = indicesModulos[i];
			newModulo.id = nodoModulo.id;

			vector<int> indicesLecciones;
			jerarquia.obtenerAdyacentes(newModulo.idx, indicesLecciones);
			newModulo.totalLecciones = (int)indicesLecciones.size();

			for (int j = 0; j < (int)indicesLecciones.size(); j++) {
				NodoJerarquia nodoLeccion = jerarquia.obtenerNodo(indicesLecciones[j]);
				ProgresoLeccion newLeccion;
				newLeccion.idx = indicesLecciones[j];
				newLeccion.id = nodoLeccion.id;

				vector<int> indicesEjercicios;
				jerarquia.obtenerAdyacentes(newLeccion.idx, indicesEjercicios);
				newLeccion.totalEjercicios = (int)indicesEjercicios.size();

				for (int k = 0; k < (int)indicesEjercicios.size(); k++) {
					NodoJerarquia nodoEjercicio = jerarquia.obtenerNodo(indicesEjercicios[k]);
					newLeccion.idsEjercicios.push_back(nodoEjercicio.id);
				}

				newModulo.progresoLecciones.push_back(newLeccion);
			}
			progresoModulos.push_back(newModulo);
		}
	}
	
	void actualizarProgreso() {

		auto porcentaje = [](int completado, int total) {
			if (total <= 0) return 0.0;
			return (double) completado / total * 100;
			};

		if (idxCurso < 0 || idxCurso >= (int)cantidad.size()) {
			progresoCurso = 0.0;
			return;
		}

		int totalEjerciciosCurso = 0;
		int totalModulos = cantidad[idxCurso];
		if (totalModulos <= 0)
			return;

		if (progresoModulos.empty()) {
			progresoCurso = 0.0;
			return;
		}

		int modulosCompletados = 0;

		for (int i = 0; i < (int)progresoModulos.size(); i++) {
			ProgresoModulo& modulo = progresoModulos[i];
			int leccionesCompletadas = 0;

			for (int j = 0; j < (int)modulo.progresoLecciones.size(); j++) {
				ProgresoLeccion& leccion = modulo.progresoLecciones[j];

				int ejerciciosCompletados = 0;
				for (int k = 0; k < (int)leccion.idsEjercicios.size(); k++) {
					if (historialEjercicios.existe(leccion.idsEjercicios[k])) {
						ejerciciosCompletados++;
					}
					totalEjerciciosCurso++;
				}

				leccion.progreso = porcentaje(ejerciciosCompletados, leccion.totalEjercicios);

				if (leccion.progreso >= 100.0) {
					leccionesCompletadas++;
				}
			}

			modulo.progreso = porcentaje(leccionesCompletadas, modulo.totalLecciones);

			if (modulo.progreso >= 100.0) {
				modulosCompletados++;
			}
		}

		progresoCurso = porcentaje(historialEjercicios.getCantidad(), totalEjerciciosCurso);
	}
};