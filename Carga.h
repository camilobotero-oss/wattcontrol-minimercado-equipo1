// Carga.h - clase base abstracta
#pragma once
#include "configuracion.h"
#include "funciones.h"

class Carga {
protected:
    string nombre;
    float potenciaKW;
    bool encendida;
    int horasUso;

public:
    Carga(string n, float p) {
        nombre = n;
        potenciaKW = p;
        encendida = false;
        horasUso = 0;
    }

    virtual ~Carga() {}

    // Polimorfismo: cada hija tiene su propia regla
    virtual bool debeEncender(int hora, float precio, float embalses) = 0;

    virtual bool esAplazable() { return false; }
    virtual int getHorasMinimas() { return 0; }

    void encender() { encendida = true; }
    void apagar() { encendida = false; }

    void registrarHora() {
        if (encendida) horasUso++;
    }

    void reiniciarDia() {
        encendida = false;
        horasUso = 0;
    }

    bool faltanHoras() { return horasUso < getHorasMinimas(); }
    float kwhUsados() { return potenciaKW * horasUso; }

    string getNombre() { return nombre; }
    float getPotencia() { return potenciaKW; }
    bool estaEncendida() { return encendida; }
    int getHorasUso() { return horasUso; }
};
