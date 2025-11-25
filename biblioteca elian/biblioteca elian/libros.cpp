#include "Libros.h"
#include <iostream>
#include <limits>
using namespace std;

void Libros::cargar() {
    cout << "Titulo: ";
    cin.getline(titulo, 50);
    cout << "Autor: ";
    cin.getline(autor, 30);
    cout << "Editorial: ";
    cin.getline(editorial, 30);
    cout << "Stock: ";
    stock=leerEntero();
    fechaalta.cargar();
    eliminado = false;
}

void Libros::mostrar() const {
    if (!eliminado) {
        cout << "ID: " << idLibro
             << " | Titulo: " << titulo
             << " | Autor: " << autor
             << " | Editorial: " << editorial
             << " | Fecha de alta: ";
        fechaalta.mostrar();
        cout << " | Stock: " << stock << endl;
    }
}

void Libros::buscar(int id){
    Libros libro;
    FILE *p = fopen("libros.dat", "rb");
    if(!p){
        cout << "No se pudo abrir el archivo" << endl;
        return;
    }

    bool encontrado = false;
    while (fread(&libro, sizeof(Libros), 1, p)){
        if(libro.getIdLibro() == id && !libro.getEliminado()){
            libro.mostrar();
            encontrado = true;
            break;
        }
    }

    if (!encontrado){
        cout << "No existe el libro con ese ID" << endl;
    }
    fclose(p);
}

bool Libros::guardar() {
    FILE *p = fopen("libros.dat", "ab");
    if (p == NULL) return false;
    fwrite(this, sizeof(Libros), 1, p);
    fclose(p);
    return true;
}

bool Libros::leer(int pos) {
    FILE *p = fopen("libros.dat", "rb");
    if (p == NULL) return false;
    fseek(p, pos * sizeof(Libros), 0);
    bool leyo = fread(this, sizeof(Libros), 1, p);
    fclose(p);
    return leyo;
}

bool Libros::modificar(int pos) {
    FILE *p = fopen("libros.dat", "rb+");
    if (p == NULL) return false;
    fseek(p, pos * sizeof(Libros), 0);
    bool ok = fwrite(this, sizeof(Libros), 1, p);
    fclose(p);
    return ok;
}

bool Libros::existeId(int id) {
    Libros libro;
    FILE *p = fopen("libros.dat", "rb");
    if (p == NULL) return false;

    while (fread(&libro, sizeof(Libros), 1, p)) {
        if (!libro.getEliminado() && libro.getIdLibro() == id) {
            fclose(p);
            return true;
        }
    }

    fclose(p);
    return false;
}

void Libros::buscarPorAutor() {
    char autorBuscado[30];
    cout << "Ingrese el nombre del autor a buscar: ";
    cin.getline(autorBuscado, 30);

    FILE *p = fopen("libros.dat", "rb");
    if (p == NULL) {
        cout << "No se pudo abrir el archivo de libros.\n";
        return;
    }

    Libros reg;
    bool encontrado = false;
    int cont = 0;

    cout << "\n=== RESULTADOS DE LA BUSQUEDA ===\n";
    while (fread(&reg, sizeof(Libros), 1, p)) {
        if (strstr(reg.getAutor(), autorBuscado) != NULL && !reg.getEliminado()) {
            reg.mostrar();
            encontrado = true;
            cont++;
        }
    }

    if (encontrado) {
        cout << "\nCantidad de libros encontrados: " << cont << endl;
    } else {
        cout << "\nNo se encontraron libros de ese autor.\n";
    }

    fclose(p);
}

void Libros::idAutomatico(){
    Libros lib;
    idLibro = 1;
    int pos = 0;

    while (lib.leer(pos)){
        if(lib.getIdLibro() >= idLibro){
            idLibro = lib.getIdLibro() + 1;
        }
        pos++;
    }
}
int Libros::leerEntero() {
    int valor;
    cin >> valor;

    while (cin.fail()) {
        cin.clear();             // limpia el error
        cin.ignore(1000, '\n');  // elimina lo ingresado inválido
        cout << "Entrada invalida. Intente nuevamente: ";
        cin >> valor;
    }

    return valor;
}
