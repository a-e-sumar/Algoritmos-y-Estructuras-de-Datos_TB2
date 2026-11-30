#include <iostream>
#include <windows.h>
using namespace std;
#include "Controlador.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Controlador* controlador = new Controlador();

    controlador->programa();

    delete controlador;
    return 0;
}