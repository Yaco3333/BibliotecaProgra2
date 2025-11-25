#include "funciones.h"
#include <iostream>
using namespace std;

int main() {
    int opcion;
    do {
        cout << "\n=============================\n";
        cout << "    SISTEMA BIBLIOTECA\n";
        cout << "=============================\n";
        cout << "1. Gestionar Libros\n";
        cout << "2. Gestionar Socios\n";
        cout << "3. Gestionar Prestamos\n";
        cout << "0. Salir\n";
        cout << "=============================\n";
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();

        switch(opcion){
            case 1:
                menuLibros();
                break;
            case 2:
                menuSocios();
                break;
            case 3:
                menuPrestamos();
                break;
            case 0:
                cout << "\nGracias por usar el sistema!\n";
                break;
            default:
                cout << "\nOpcion invalida\n";
                break;
        }
    } while(opcion != 0);

    return 0;
}
