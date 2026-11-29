// Medidor.h - parte del Negocio (composicion), acumula kWh y costo
#pragma once
#include "configuracion.h"
#include "funciones.h"

class Medidor {
private:
    float kwhConGestor, costoConGestor;
    float kwhSinGestor, costoSinGestor;

public:
    Medidor() { reiniciar(); }

    void reiniciar() {
        kwhConGestor = 0; costoConGestor = 0;
        kwhSinGestor = 0; costoSinGestor = 0;
    }

    void registrarConGestor(float kw, float precio) {
        kwhConGestor += kw;
        costoConGestor += costo(kw, precio);
    }

    void registrarSinGestor(float kw, float precio) {
        kwhSinGestor += kw;
        costoSinGestor += costo(kw, precio);
    }

    float getKwhConGestor() { return kwhConGestor; }
    float getCostoConGestor() { return costoConGestor; }
    float getKwhSinGestor() { return kwhSinGestor; }
    float getCostoSinGestor() { return costoSinGestor; }
};
