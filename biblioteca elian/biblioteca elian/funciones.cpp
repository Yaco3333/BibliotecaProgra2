#include "funciones.h"
#include "libros.h"
#include "Socio.h"
#include "Prestamo.h"
#include <iostream>
#include <limits>
using namespace std;

void menuLibros() {
    int op;
    do {
        cout << "\n===== MENU LIBROS =====\n";
        cout << "1. Alta\n";
        cout << "2. Listar\n";
        cout << "3. Baja logica\n";
        cout << "4. Buscar por ID\n";
        cout << "5. Buscar por autor\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> op;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (op) {
            case 1: {
                Libros obj;
                obj.idAutomatico();
                obj.cargar();
                if(obj.guardar()){
                    cout << "Libro guardado correctamente!\n";
                } else {
                    cout << "Error al guardar\n";
                }
                break;
            }

            case 2: {
                Libros obj;
                int pos = 0;
                cout << "\n=== LISTADO DE LIBROS ===\n";
                while (obj.leer(pos++)) {
                    obj.mostrar();
                }
                break;
            }

            case 3: {
                int id;
                cout << "Ingrese ID del libro a eliminar: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                Libros obj;
                int pos = 0;
                bool encontrado = false;

                while (obj.leer(pos)) {
                    if (obj.getIdLibro() == id && !obj.getEliminado()) {
                        obj.mostrar();
                        cout << "\n¿Confirmar eliminacion? (1=Si, 0=No): ";
                        int conf;
                        cin >> conf;
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        if(conf == 1){
                            obj.setEliminado(true);
                            obj.modificar(pos);
                            cout << "Libro eliminado\n";
                        } else {
                            cout << "Operacion cancelada\n";
                        }
                        encontrado = true;
                        break;
                    }
                    pos++;
                }

                if(!encontrado){
                    cout << "No se encontro el libro\n";
                }
                break;
            }

            case 4: {
                int id;
                cout << "Ingrese ID del libro: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                Libros obj;
                obj.buscar(id);
                break;
            }

            case 5: {
                Libros obj;
                obj.buscarPorAutor();
                break;
            }

            case 0:
                cout << "Volviendo...\n";
                break;

            default:
                cout << "Opcion invalida\n";
                break;
        }

    } while (op != 0);
}

void menuSocios() {
    int op;
    do {
        cout << "\n===== MENU SOCIOS =====\n";
        cout << "1. Alta\n";
        cout << "2. Listar\n";
        cout << "3. Baja logica\n";
        cout << "4. Buscar por ID\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> op;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (op) {
            case 1: {
                Socio obj;
                obj.cargar();
                if(obj.guardar()){
                    cout << "Socio guardado correctamente!\n";
                } else {
                    cout << "Error al guardar\n";
                }
                break;
            }

            case 2: {
                Socio obj;
                int pos = 0;
                cout << "\n=== LISTADO DE SOCIOS ===\n";
                while (obj.leer(pos++)){
                    obj.mostrar();
                }
                break;
            }

            case 3: {
                int id;
                cout << "Ingrese ID del socio a eliminar: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                Socio obj;
                int pos = 0;
                bool encontrado = false;

                while (obj.leer(pos)) {
                    if (obj.getIdSocio() == id && !obj.getEliminado()) {
                        obj.mostrar();
                        cout << "\n¿Confirmar eliminacion? (1=Si, 0=No): ";
                        int conf;
                        cin >> conf;
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        if(conf == 1){
                            obj.setEliminado(true);
                            obj.modificar(pos);
                            cout << "Socio eliminado\n";
                        } else {
                            cout << "Operacion cancelada\n";
                        }
                        encontrado = true;
                        break;
                    }
                    pos++;
                }

                if(!encontrado){
                    cout << "No se encontro el socio\n";
                }
                break;
            }

            case 4: {
                int id;
                cout << "Ingrese ID del socio: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                Socio obj;
                obj.buscar(id);
                break;
            }

            case 0:
                cout << "Volviendo...\n";
                break;

            default:
                cout << "Opcion invalida\n";
                break;
        }

    } while (op != 0);
}

void menuPrestamos() {
    int op;
    do {
        cout << "\n===== MENU PRESTAMOS =====\n";
        cout << "1. Alta\n";
        cout << "2. Listar activos\n";
        cout << "3. Buscar por ID de prestamo\n";
        cout << "4. Historial por año\n";
        cout << "5. Historial por mes\n";
        cout << "6. Devolucion\n";
        cout << "7. Buscar por ID de libro\n";
        cout << "8. Buscar por nombre de socio\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        cin >> op;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (op) {
            case 1: {
                Prestamo obj;
                obj.cargar();
                break;
            }

            case 2: {
                Prestamo obj;
                int pos = 0;
                cout << "\n=== PRESTAMOS ACTIVOS ===\n";
                while (obj.leer(pos++)) {
                    if (obj.getActivo()) {
                        obj.mostrar();
                    }
                }
                break;
            }

            case 3: {
                int id;
                cout << "Ingrese ID del prestamo: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                Prestamo obj;
                obj.buscar(id);
                break;
            }

            case 4: {
                int anio;
                cout << "Ingrese año: ";
                cin >> anio;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                Prestamo obj;
                obj.buscaranio(anio);
                break;
            }

            case 5: {
                Prestamo obj;
                obj.historial();
                break;
            }

            case 6: {
                Prestamo obj;
                obj.devolucion();
                break;
            }

            case 7: {
                Prestamo obj;
                obj.buscarPorIdLibro();
                break;
            }

            case 8: {
                Prestamo obj;
                obj.buscarPorNombreSocio();
                break;
            }

            case 0:
                cout << "Volviendo...\n";
                break;

            default:
                cout << "Opcion invalida\n";
                break;
        }

    } while (op != 0);
}
