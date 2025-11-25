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
