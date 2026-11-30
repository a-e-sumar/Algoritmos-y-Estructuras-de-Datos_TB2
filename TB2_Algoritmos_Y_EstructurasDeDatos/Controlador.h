#pragma once
#include "Generador.h"
#include "Pantallas.h"
#include "GestorArchivos.h"
#include "EjercicioCola.h"

class Controlador
{
private:
	bool corriendo;
	Estudiante* estudiante;
	Profesor* profesor;
	Curso curso;
	Evaluacion evaluacion;
	Progreso progreso;
	ProfesorBST<Profesor> profesoresEstructura;
	EstudianteHashTable<Estudiante> estudiantesEstructura;
	CursoAVL<Curso> cursosEstructura;
	ModuloAVL<Modulo> modulosEstructura;
	LeccionListaDoble<Leccion> leccionesEstructura;
	EjercicioHashTable<Ejercicio> ejerciciosEstructura;
	EstudianteGestor gestor;
	GestorArchivos gestorArchivos;
	Jerarquia<NodoJerarquia> jerarquiaEstructura;
	ProgresoHashTable<Progreso> progresosEstructura;

public:
	Controlador() {
		corriendo = true;
		estudiante = nullptr;
		profesor = nullptr;
	}
	~Controlador() {

	}

	void cargarDatos() {
		if (gestorArchivos.existeContenido()) {
			gestorArchivos.cargarContenido(profesoresEstructura, estudiantesEstructura, cursosEstructura, modulosEstructura, leccionesEstructura, ejerciciosEstructura);
			generarJerarquia(jerarquiaEstructura, cursosEstructura, modulosEstructura, leccionesEstructura);
			gestorArchivos.cargarProgresos(progresosEstructura, estudiantesEstructura, cursosEstructura, jerarquiaEstructura);
		}
		else {
			generarTodo(jerarquiaEstructura, profesoresEstructura, estudiantesEstructura, cursosEstructura, modulosEstructura, leccionesEstructura, ejerciciosEstructura, progresosEstructura);
			gestorArchivos.guardarContenido(profesoresEstructura, estudiantesEstructura, cursosEstructura, modulosEstructura, leccionesEstructura, ejerciciosEstructura);
			gestorArchivos.guardarHistorialesEjercicios(progresosEstructura, cursosEstructura);
		}
	}

	void adminLogica() {
		int op;
		do {
			op = pantallaAdmin();
			switch (op)
			{
			case 1:
			{
				estudiantesEstructura.mostrar();
				pausarPantalla();
				break;
			}
			case 2:
			{
				profesoresEstructura.mostrar();
				pausarPantalla();
				break;
			}
			case 3:
			{
				cursosEstructura.listarCursos();
				pausarPantalla();
				break;
			}
			case 4:
			{
				modulosEstructura.listarModulos();
				pausarPantalla();
				break;
			}
			case 5:
			{
				leccionesEstructura.mostrar();
				pausarPantalla();
				break;
			}
			case 6:
			{
				jerarquiaEstructura.mostrarGrafo();
				pausarPantalla();
				break;
			}
			case 7:
			{
				pantallaCierreSesion();
				break;
			}
			default:
				break;
			}
		} while (op != 7);
	}

	void profesorLogica() {
		int opProfesor;
		int idCurso = profesor->getIdCurso();
		vector<int> estu = cursosEstructura.getCurso(idCurso)->getIdsEstudiantes();
		EstudianteGestor gestor(estu, &estudiantesEstructura);
		do {
			opProfesor = pantallaProfesor(profesor->getNombre());
			switch (opProfesor)
			{
			case 1: {
				gestor.listarEstudiantes();
				pausarPantalla();
				break;
			}
			case 2: { // IMPLEMENTAR
				cout << "Por implementar..." << endl;
				pausarPantalla();
				break;
			}
			case 3: { // IMPLEMENTAR
				cout << "Por implementar..." << endl;
				pausarPantalla();
				break;
			}
			case 4: {
				int idBuscado;
				cout << "Ingrese el ID del estudiante a buscar: ";
				cin >> idBuscado;
				gestor.buscarEstudiante(idBuscado);
				pausarPantalla();
				break;
			}
			case 5: {
				gestor.mayorProgreso();
				pausarPantalla();
				break;
			}
			case 6: {
				gestor.menorProgreso();
				pausarPantalla();
				break;
			}
			case 7: {
				gestor.ordenarProgreso();
				pausarPantalla();
				break;
			}
			case 8: {
				gestor.ordenarID();
				pausarPantalla();
				break;
			}
			case 9: {
				gestor.ordenarNombre();
				pausarPantalla();
				break;
			}
			case 10: {
				cursosEstructura.getCurso(idCurso)->mostrarCurso();
				pausarPantalla();
				break;
			}
			case 11: {
				pantallaCierreSesion();
				break;
			}
			default:
				break;
			}
		} while (opProfesor != 11);
	}
	void estudianteLogica() {
		int opEstudiante;
		int idCurso = estudiante->getIdCurso();

		do {
			opEstudiante = pantallaEstudiante(estudiante->getNombre());
			switch (opEstudiante)
			{
			case 1:
			{
				logicaCurso();
				pausarPantalla();
				break;
			}
			case 2:
			{
				progresosEstructura.getProgreso(estudiante->getId())->mostrar();
				pausarPantalla();
				break;
			}
			case 3:
			{
				// Solo muestra los ids de los ejercicios completados, no muestra mas infromacion de cada ejercicio, 
				// Para ver mas informacion de cada ejercicio, se puede buscar en la tabla hash de ejercicios
				// Potencialmente se puede cambiar para que el estudiante seleccione un ejercicio y se muestre mas informacion
				progresosEstructura.getProgreso(estudiante->getId())->getHistorialEjercicios().mostrarHistorial();
				pausarPantalla();
				break;
			}
			case 4:
			{
				pantallaCierreSesion();
				break;
			}
			default:
				break;
			}
		} while (opEstudiante != 4);
	}
	void logicaCurso() {
		Curso* curso = cursosEstructura.getCurso(estudiante->getIdCurso());
		if (curso == nullptr) {
			cout << "No se encontro el curso" << endl;
			return;
		}

		vector<int> idsModulos = curso->getIdsModulos();
		int opcionModulo;

		do {
			opcionModulo = pantallaCurso(curso->getNombre(), idsModulos);

			if (opcionModulo != (int)idsModulos.size() + 1) {
				int idModulo = idsModulos[opcionModulo - 1];
				Modulo* modulo = modulosEstructura.getModulo(idModulo);
				if (modulo != nullptr) {
					logicaModulo(idModulo);
				}
				else {
					cout << "No se encontro el modulo" << endl;
				}
				pausarPantalla();
			}
		} while (opcionModulo != (int)idsModulos.size() + 1);
	}
	void logicaModulo(int idModulo) {
		Modulo* modulo = modulosEstructura.getModulo(idModulo);
		if (modulo == nullptr) {
			cout << "No se encontro el modulo" << endl;
			return;
		}

		vector<int> idsLecciones = modulo->getIdsLecciones();
		int cantidadLecciones = (int)idsLecciones.size();
		int opcionLeccion;

		do {
			opcionLeccion = pantallaModulo(modulo->getNombre(), idsLecciones);

			if (opcionLeccion != cantidadLecciones + 1) {
				int idLeccion = idsLecciones[opcionLeccion - 1];
				Leccion leccion = leccionesEstructura.getLeccion(idLeccion);
				logicaLeccion(leccion, opcionLeccion, idsLecciones);
			}
		} while (opcionLeccion != cantidadLecciones + 1);
	}
	void logicaLeccion(Leccion leccion, int indice, vector<int> idsLecciones) {
		int opcionLeccion;
		do {
			opcionLeccion = pantallaLeccion(leccion.getNombre(), leccion.getContenido());
			switch (opcionLeccion)
			{
			case 1:
			{
				// Lógica para ejercicios
				logicaEjercicio(leccion.getIdsEjercicios());
				pausarPantalla();
				break;
			}
			case 2:
			{
				// Lógica para siguiente lección
				if (indice + 1 <= (int)idsLecciones.size()) {
					int idSiguienteLeccion = idsLecciones[indice];
					leccion = leccionesEstructura.getLeccion(idSiguienteLeccion);
					indice++;
				}
				else {
					cout << "No hay lección siguiente" << endl;
					pausarPantalla();
				}
				break;
			}
			case 3:
			{
				// Lógica para lección anterior
				if (indice - 1 > 0) {
					int idAnteriorLeccion = idsLecciones[indice - 2];
					leccion = leccionesEstructura.getLeccion(idAnteriorLeccion);
					indice--;
				}
				else {
					cout << "No hay lección anterior" << endl;
					pausarPantalla();
				}
				break;
			}
			case 4: 
			{
				cout << "Saliendo de la lección..." << endl;
				pausarPantalla();
				break;
			}				
			case 5:
				pantallaCierreSesion();
				break;
			default:
				break;
			}
		} while (opcionLeccion != 4 && opcionLeccion != 5);
	}

	void logicaEjercicio(vector<int> idsEjercicios) {
		Progreso* progresoActual = progresosEstructura.getProgreso(estudiante->getId());
		HistorialEjercicio& historial = progresoActual->getHistorialEjercicios();
		EjercicioCola<int> colaEjercicios;

		int correctos = 0;
		int incorrectos = 0;
		bool salir = false;
		string respuesta;

		for (int i = 0; i < (int)idsEjercicios.size(); i++) {

			int idEjercicio = idsEjercicios[i];
			if (historial.existe(idEjercicio)) {
				continue;
			}

			colaEjercicios.encolar(idEjercicio);
		}

		if (colaEjercicios.estaVacia()) {
			cout << "\nYa completaste todos los ejercicios de esta leccion.\n";
			pausarPantalla();
			return;
		}

		limpiarPantalla();
		cout << "\n=== Ejercicios ===\n";
		cout << "Escribe 0 para salir a la leccion\n";

		while (!colaEjercicios.estaVacia() && !salir) {
			Ejercicio* ejercicioActual = colaEjercicios.getEjercicioActual(ejerciciosEstructura);

			if (ejercicioActual == nullptr) {
				cout << "\nNo se encontro el ejercicio en la tabla hash\n";
				colaEjercicios.desencolar();
				continue;
			}

			ejercicioActual->mostrarEjercicio();
			cout << "\nRespuesta (A, B o C | 0 para salir): ";
			cin >> respuesta;

			if (respuesta == "0") {
				salir = true;
				break;
			}

			if (ejercicioActual->verificarRespuesta(respuesta)) {

				cout << "\nRespuesta correcta!\n";
				if (progresoActual->registrarEjercicio(ejercicioActual->getIdEjercicio())) {
					correctos++;
					colaEjercicios.desencolar();
				}
			}
			else {
				cout << "\nRespuesta incorrecta\nIntenta nuevamente o escribe 0 para salir\n";
				//cout << "\n[DEBUG] Respuesta ingresada: " << respuesta << endl;
				//cout << "[DEBUG] Respuesta guardada: " << ejercicioActual->getRespuesta() << endl;
				incorrectos++;
			}

			cout << "\nEjercicios restantes: " << colaEjercicios.getCantidad() << endl;
		}

		progresoActual->actualizarProgreso();
		estudiante->setProgreso(progresoActual->getProgresoCurso());
	}

	int pantallaCurso(string nombreCurso, vector<int> idsModulos) {
		int opcion;
		do {
			limpiarPantalla();
			encabezadoPantalla("CURSO");
			cout << "Nombre del curso: " << nombreCurso << endl << endl;
			for (int i = 0; i < idsModulos.size(); i++)
			{
				cout << i + 1 << ". " << modulosEstructura.getModulo(idsModulos[i])->getNombre();
				cout << endl;
			}
			cout << idsModulos.size() + 1 << ". Salir del curso" << endl << endl;
			cout << "Selecciona: ";
			cin >> opcion;
		} while (opcion < 1 || opcion > idsModulos.size() + 1);
		return opcion;
	}
	int pantallaModulo(string nombreModulo, vector<int> idsLecciones) {
		int opcion;
		do {
			limpiarPantalla();
			encabezadoPantalla("MODULO");
			cout << "Nombre del modulo: " << nombreModulo << endl << endl;
			for (int i = 0; i < idsLecciones.size(); i++)
			{
				cout << i + 1 << ". " << leccionesEstructura.getLeccion(idsLecciones[i]).getNombre();
				cout << endl;
			}
			cout << idsLecciones.size() + 1 << ". Salir del modulo" << endl << endl;
			cout << "Selecciona: ";
			cin >> opcion;
		} while (opcion < 1 || opcion > idsLecciones.size() + 1);
		return opcion;
	}

	void programa() {
		cargarDatos();
		// Descomentar/comentar pause para ver mensajes del generador
		pausarPantalla();
		int op;
		int id;
		auto esProfesor = [](int id) { return id >= PROFESOR_BASE && id <= PROFESOR_LIMITE; };
		auto esEstudiante = [](int id) { return id >= ESTUDIANTE_BASE && id <= ESTUDIANTE_LIMITE; };
		do {
			op = pantallaInicio();
			if (op == 1) {
				id = pantallaInicioSesion();
				if (esProfesor(id)) {
					//Buscar profesor
					profesor = profesoresEstructura.getProfesor(id);
					if (profesor == nullptr) {
						cout << "NO se encontro el ID. Intentelo de nuevo" << endl;
					}
					else {
						profesorLogica();
					}
				}
				else if (esEstudiante(id)) {
					//Buscar estudiante
					estudiante = estudiantesEstructura.getEstudiante(id);
					if (estudiante == nullptr) {
						cout << "NO se encontro el ID. Intentelo de nuevo" << endl;
					}
					else {
						estudianteLogica();
					}
				}
				else if (id == 1) {
					adminLogica();
				}
				else {
					cout << "ID invalido. Intentelo de nuevo" << endl;
				}
			}
			else {
				pantallaCierreSesion();
				corriendo = false;
			}
		} while (op != 2);
	}
};