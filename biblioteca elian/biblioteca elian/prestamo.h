#ifndef PRESTAMO_H
#define PRESTAMO_H

#include "Fecha.h"

class Prestamo {
private:
    int idPrestamo;
    int idSocio;
    int idLibro;
    bool activo;
    Fecha fechaPrestamo;
    Fecha fechaDevolucion;

public:
    void cargar();
    void mostrar() const;
    void buscar(int id);
    void buscaranio(int num);
    void idAutomatico();
    void historial();
    void devolucion();
    void buscarPorIdLibro();
    void buscarPorNombreSocio();

    int getIdPrestamo() const { return idPrestamo; }
    int getIdSocio() const { return idSocio; }
    int getIdLibro() const { return idLibro; }
    bool getActivo() const { return activo; }

    bool guardar();
    bool leer(int pos);
    bool modificar(int pos);
};

#endif
