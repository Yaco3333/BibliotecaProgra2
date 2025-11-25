#include "Socio.h"
#include <iostream>
#include <cstring>
#include <limits>
using namespace std;

void Socio::cargar() {
    idAutomatico();
    Persona::cargar();

    cout << "Telefono: ";
    cin.getline(telefono, 30);
    cout << "Direccion: ";
    cin.getline(direccion, 50);
    cout << "Correo electronico: ";
    cin.getline(correo, 40);
    cout << "Fecha de alta del socio: " << endl;
    fechaalta.cargar();
    eliminado = false;
}

void Socio::mostrar() const {
    if (!eliminado) {
        cout << "ID: " << idSocio << " | ";
        Persona::mostrar();
        cout << " | Tel: " << telefono
             << " | Direccion: " << direccion
             << " | Correo: " << correo
             << " | Fecha alta: ";
        fechaalta.mostrar();
        cout << endl;
    }
}

void Socio::buscar(int id){
    Socio socios;
    FILE *p = fopen("socios.dat", "rb");
    if(!p){
        cout << "No se pudo abrir el archivo" << endl;
        return;
    }

    bool encontrado = false;
    while (fread(&socios, sizeof(Socio), 1, p)){
        if(socios.getIdSocio() == id && !socios.getEliminado()){
            socios.mostrar();
            encontrado = true;
            break;
        }
    }

    if (!encontrado){
        cout << "No existe el socio con ese ID" << endl;
    }
    fclose(p);
}

bool Socio::guardar() {
    FILE *p = fopen("socios.dat", "ab");
    if (p == NULL) return false;
    fwrite(this, sizeof(Socio), 1, p);
    fclose(p);
    return true;
}

bool Socio::leer(int pos) {
    FILE *p = fopen("socios.dat", "rb");
    if (p == NULL) return false;
    fseek(p, pos * sizeof(Socio), 0);
    bool leyo = fread(this, sizeof(Socio), 1, p);
    fclose(p);
    return leyo;
}

bool Socio::modificar(int pos) {
    FILE *p = fopen("socios.dat", "rb+");
    if (p == NULL) return false;
    fseek(p, pos * sizeof(Socio), 0);
    bool ok = fwrite(this, sizeof(Socio), 1, p);
    fclose(p);
    return ok;
}

bool Socio::existeId(int id) {
    Socio socios;
    FILE *p = fopen("socios.dat", "rb");
    if (p == NULL) return false;

    while (fread(&socios, sizeof(Socio), 1, p)) {
        if (!socios.getEliminado() && socios.getIdSocio() == id) {
            fclose(p);
            return true;
        }
    }

    fclose(p);
    return false;
}

void Socio::idAutomatico(){
    Socio soc;
    idSocio = 1;
    int pos = 0;

    while (soc.leer(pos)){
        if(soc.getIdSocio() >= idSocio){
            idSocio = soc.getIdSocio() + 1;
        }
        pos++;
    }
}
