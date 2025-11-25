#ifndef SOCIO_H
#define SOCIO_H

#include "fecha.h"
#include "persona.h"

class Socio : public Persona {
private:
    int idSocio;
    char telefono[30];
    char direccion[50];
    char correo[40];
    Fecha fechaalta;
    bool eliminado;

public:
    void cargar();
    void mostrar() const;
    void buscar(int id);
    void idAutomatico();

    int getIdSocio() const { return idSocio; }
    bool getEliminado() const { return eliminado; }
    void setEliminado(bool e) { eliminado = e; }

    bool guardar();
    bool leer(int pos);
    bool modificar(int pos);
    bool existeId(int id);
};

#endif // SOCIO_H


