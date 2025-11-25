
#include "persona.h"
#include <iostream>
#include <cstring>
using namespace std;

Persona::Persona() {
    strcpy(nombre, "");
    strcpy(apellido, "");
    strcpy(mail, "");
    strcpy(pais, "");
}

void Persona::cargar() {
    cout << "Nombre: ";
    cin.getline(nombre, 30);
    cout << "Apellido: ";
    cin.getline(apellido, 30);
    cout << "Mail: ";
    cin.getline(mail, 50);
    cout << "Pais: ";
    cin.getline(pais, 30);
}

void Persona::mostrar() const {
    cout << nombre << " " << apellido << " | " << mail << " | " << pais;
}

void Persona::setNombre(const char* n){
    strncpy(nombre, n, 29);
    nombre[29] = 0;
}

void Persona::setApellido(const char* a){
    strncpy(apellido, a, 29);
    apellido[29] = 0;
}

void Persona::setMail(const char* m){
    strncpy(mail, m, 49);
    mail[49] = 0;
}

void Persona::setPais(const char* p){
    strncpy(pais, p, 29);
    pais[29] = 0;
}

// ============================================================================
// AUTOR.H
// ============================================================================
#ifndef AUTOR_H
#define AUTOR_H

#include "persona.h"
#include <cstdio>

class Autor : public Persona {
private:
    int idAutor;
    char nacionalidad[30];
    int cantidadObras;
    bool eliminado;

public:
    Autor();
    void cargar();
    void mostrar() const;
    void buscar(int id);
    void idAutomatico();

    int getIdAutor() const;
    bool getEliminado() const;
    void setNacionalidad(const char* n);
    void setCantidadObras(int c);

    bool guardar();
    bool leer(int pos);
};

#endif
