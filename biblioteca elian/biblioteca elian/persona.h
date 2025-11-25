#ifndef PERSONA_H
#define PERSONA_H

class Persona {
protected:
    char nombre[30];
    char apellido[30];
    char mail[50];
    char pais[30];

public:
    Persona();
    void cargar();
    void mostrar() const;

    const char* getNombre() const { return nombre; }
    const char* getApellido() const { return apellido; }
    const char* getMail() const { return mail; }
    const char* getPais() const { return pais; }

    void setNombre(const char* n);
    void setApellido(const char* a);
    void setMail(const char* m);
    void setPais(const char* p);
};

#endif
