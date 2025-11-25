#include "Prestamo.h"
#include "libros.h"
#include "socio.h"
#include <iostream>
#include <cstring>
#include <limits>
using namespace std;

void Prestamo::cargar() {
    cout << "ID Socio: ";
    cin >> idSocio;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Socio soc;
    int posSoc = 0;
    bool encontradoSoc = false;

    while (soc.leer(posSoc)){
        if (soc.getIdSocio() == idSocio && !soc.getEliminado()){
            encontradoSoc = true;
            break;
        }
        posSoc++;
    }

    if(!encontradoSoc){
        cout << "No existe el socio o esta eliminado" << endl;
        return;
    }

    cout << "ID Libro: ";
    cin >> idLibro;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Libros lib;
    int posLib = 0;
    bool encontradoLib = false;

    while (lib.leer(posLib)){
        if (lib.getIdLibro() == idLibro && !lib.getEliminado()){
            encontradoLib = true;
            if (lib.getStock() > 0){
                idAutomatico();
                cout << "Fecha Prestamo: \n";
                fechaPrestamo.cargar();
                cout << "Fecha Devolucion: \n";
                fechaDevolucion.cargardo();
                int stock = lib.getStock() - 1;
                lib.setStock(stock);
                lib.modificar(posLib);
                activo = true;

                if(guardar()){
                    cout << "Prestamo registrado con exito!" << endl;
                } else {
                    cout << "Error al guardar el prestamo" << endl;
                }
            } else {
                cout << "No hay stock disponible" << endl;
            }
            break;
        }
        posLib++;
    }

    if(!encontradoLib){
        cout << "No existe el libro o esta eliminado" << endl;
    }
}

void Prestamo::mostrar() const {
    cout << "Prestamo ID: " << idPrestamo
         << " | Socio: " << idSocio
         << " | Libro: " << idLibro
         << " | Prestado: ";
    fechaPrestamo.mostrar();
    cout << " | Devolucion: ";
    fechaDevolucion.mostrar();
    cout << " | Activo: " << (activo ? "SI" : "NO") << endl;
}

bool Prestamo::guardar() {
    FILE *p = fopen("prestamos.dat", "ab");
    if (p == NULL) return false;
    fwrite(this, sizeof(Prestamo), 1, p);
    fclose(p);
    return true;
}

void Prestamo::buscar(int id){
    Prestamo prestamo;
    FILE *p = fopen("prestamos.dat", "rb");
    if(!p){
        cout << "No se pudo abrir el archivo" << endl;
        return;
    }

    bool encontrado = false;
    while (fread(&prestamo, sizeof(Prestamo), 1, p)){
        if(prestamo.getIdPrestamo() == id){
            prestamo.mostrar();
            encontrado = true;
            break;
        }
    }

    if (!encontrado){
        cout << "No existe prestamo con ese ID" << endl;
    }
    fclose(p);
}

bool Prestamo::leer(int pos) {
    FILE *p = fopen("prestamos.dat", "rb");
    if (p == NULL) return false;
    fseek(p, pos * sizeof(Prestamo), 0);
    bool leyo = fread(this, sizeof(Prestamo), 1, p);
    fclose(p);
    return leyo;
}

bool Prestamo::modificar(int pos) {
    FILE *p = fopen("prestamos.dat", "rb+");
    if (p == NULL) return false;
    fseek(p, pos * sizeof(Prestamo), 0);
    bool ok = fwrite(this, sizeof(Prestamo), 1, p);
    fclose(p);
    return ok;
}

void Prestamo::buscaranio(int num){
    Prestamo prestamo;
    FILE *p = fopen("prestamos.dat", "rb");
    if(!p){
        cout << "No se pudo abrir el archivo" << endl;
        return;
    }

    int cont = 0;
    cout << "\n=== PRESTAMOS DEL AÑO " << num << " ===\n";

    while (fread(&prestamo, sizeof(Prestamo), 1, p)){
        if(prestamo.fechaPrestamo.getanio() == num){
            prestamo.mostrar();
            cont++;
        }
    }

    cout << "\nTotal de prestamos: " << cont << endl;
    fclose(p);
}

void Prestamo::idAutomatico(){
    Prestamo prestamo;
    idPrestamo = 1;
    int pos = 0;

    while (prestamo.leer(pos)){
        if(prestamo.getIdPrestamo() >= idPrestamo){
            idPrestamo = prestamo.getIdPrestamo() + 1;
        }
        pos++;
    }
}

void Prestamo::historial(){
    string nombremeses[12] = {"enero", "febrero", "marzo", "abril", "mayo", "junio",
                               "julio", "agosto", "septiembre", "octubre", "noviembre", "diciembre"};
    Prestamo prestamo;
    FILE *p = fopen("prestamos.dat", "rb");
    if(!p){
        cout << "No se pudo abrir el archivo" << endl;
        return;
    }

    for (int contmes = 0; contmes < 12; contmes++){
        int cont = 0;
        fseek(p, 0, SEEK_SET);
        cout << "\n================================================================" << endl;
        cout << "MES: " << nombremeses[contmes] << endl;
        cout << "================================================================" << endl;

        while (fread(&prestamo, sizeof(Prestamo), 1, p)){
            if(prestamo.fechaPrestamo.getmes() == contmes + 1){
                prestamo.mostrar();
                cont++;
            }
        }

        cout << "Total prestamos en " << nombremeses[contmes] << ": " << cont << endl;
    }
    fclose(p);
}

void Prestamo::devolucion(){
    int idDevolucion;
    cout << "Ingrese ID del prestamo a devolver: ";
    cin >> idDevolucion;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int pos = 0;
    bool encontrado = false;

    while (leer(pos)) {
        if (getIdPrestamo() == idDevolucion && activo) {
            cout << "\n=== PRESTAMO A DEVOLVER ===\n";
            mostrar();
            cout << "\n1 - Confirmar devolucion" << endl;
            cout << "0 - Cancelar" << endl;
            cout << "Opcion: ";

            int tecla;
            cin >> tecla;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (tecla == 1){
                activo = false;
                modificar(pos);

                // Devolver stock al libro
                Libros lib;
                int posLib = 0;
                while(lib.leer(posLib)){
                    if(lib.getIdLibro() == idLibro){
                        lib.setStock(lib.getStock() + 1);
                        lib.modificar(posLib);
                        break;
                    }
                    posLib++;
                }

                cout << "\nDevolucion registrada exitosamente!" << endl;
            } else {
                cout << "\nOperacion cancelada" << endl;
            }
            encontrado = true;
            break;
        }
        pos++;
    }

    if(!encontrado){
        cout << "\nNo se encontro prestamo activo con ese ID" << endl;
    }
}

// ============================================================================
// BUSCAR PRESTAMO POR ID DE LIBRO (CORREGIDO Y FUNCIONANDO)
// ============================================================================
void Prestamo::buscarPorIdLibro() {
    int idBuscado;
    cout << "Ingrese el ID del libro: ";
    cin >> idBuscado;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Verificar que el libro existe
    Libros lib;
    int posLib = 0;
    bool libroExiste = false;

    while(lib.leer(posLib)){
        if(lib.getIdLibro() == idBuscado){
            libroExiste = true;
            cout << "\n=== LIBRO ===\n";
            lib.mostrar();
            break;
        }
        posLib++;
    }

    if(!libroExiste){
        cout << "\nNo existe libro con ese ID" << endl;
        return;
    }

    // Buscar prestamos de ese libro
    Prestamo reg;
    bool encontrado = false;
    int cont = 0;
    int pos = 0;

    cout << "\n=== PRESTAMOS DEL LIBRO ===\n";

    while(reg.leer(pos)){
        if(reg.getIdLibro() == idBuscado){
            reg.mostrar();
            encontrado = true;
            cont++;
        }
    pos++;
    }

    if(encontrado){
        cout << "\nTotal de prestamos encontrados: " << cont << endl;
    } else {
        cout << "\nNo se encontraron prestamos para ese libro" << endl;
    }
}

// ============================================================================
// BUSCAR PRESTAMO POR NOMBRE DE SOCIO (CORREGIDO Y FUNCIONANDO)
// ============================================================================
void Prestamo::buscarPorNombreSocio() {
    char nombreBuscado[30];
    cout << "Ingrese el nombre del socio: ";
    cin.getline(nombreBuscado, 30);

    // Buscar socio por nombre
    Socio s;
    int idSocioBuscado = -1;
    FILE *fs = fopen("socios.dat", "rb");
    if(fs == NULL){
        cout << "\nNo se pudo abrir el archivo de socios" << endl;
        return;
    }

    cout << "\n=== SOCIOS ENCONTRADOS ===\n";
    bool socioEncontrado = false;

    while(fread(&s, sizeof(Socio), 1, fs)){
        if(strstr(s.getNombre(), nombreBuscado) != NULL && !s.getEliminado()){
            s.mostrar();
            idSocioBuscado = s.getIdSocio();
            socioEncontrado = true;
            break;
        }
    }

    fclose(fs);

    if(!socioEncontrado){
        cout << "\nNo existe socio con ese nombre" << endl;
        return;
    }

    // Buscar prestamos de ese socio
    Prestamo p;
    FILE *fp = fopen("prestamos.dat", "rb");
    if(fp == NULL){
        cout << "\nNo se pudo abrir el archivo de prestamos" << endl;
        return;
    }

    bool prestamoEncontrado = false;
    int cont = 0;

    cout << "\n=== PRESTAMOS DEL SOCIO ===\n";

    while(fread(&p, sizeof(Prestamo), 1, fp)){
        if(p.getIdSocio() == idSocioBuscado){
            p.mostrar();
            prestamoEncontrado = true;
            cont++;
        }
    }

    fclose(fp);

    if(prestamoEncontrado){
        cout << "\nTotal de prestamos del socio: " << cont << endl;
    } else {
        cout << "\nEl socio no tiene prestamos registrados" << endl;
    }
}
