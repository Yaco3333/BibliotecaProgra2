#ifndef LIBROS_H
#define LIBROS_H

#include "fecha.h"
#include <cstring>
#include <cstdio>

class Libros {
private:
    int idLibro;
    char titulo[50];
    char autor[30];
    char editorial[30];
    int stock;
    bool eliminado;
    Fecha fechaalta;

public:
    void cargar();
    void mostrar() const;
    void buscar(int id);
    void buscarPorAutor();
    void idAutomatico();

    int getIdLibro() const { return idLibro; }
    int getStock() const { return stock; }
    bool getEliminado() const { return eliminado; }
    const char* getAutor() const { return autor; }
    const char* getTitulo() const { return titulo; }

    void setEliminado(bool e) { eliminado = e; }
    void setStock(int s) { stock = s; }

    bool guardar();
    bool leer(int pos);
    bool modificar(int pos);
    bool existeId(int id);
    int leerEntero();
};

#endif
