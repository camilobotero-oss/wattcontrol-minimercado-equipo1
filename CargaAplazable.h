// CargaAplazable.h - hereda de Carga, espera a que la energia convenga
#pragma once
#include "Carga.h"

class CargaAplazable : public Carga {
private:
    int horasMinimas;

public:
    CargaAplazable(string n, float p, int minimas) : Carga(n, p) {
        horasMinimas = minimas;
    }

    // Reglas 2 a 5: se aplaza con embalses bajos, en hora pico o con energia cara
    bool debeEncender(int hora, float precio, float embalses) override {
        return !(embalses < NIVEL_ALERTA_EMBALSES ||
                 (hora >= PICO_INICIO && hora <= PICO_FIN) ||
                 precio > PRECIO_CARO);
    }

    bool esAplazable() override { return true; }
    int getHorasMinimas() override { return horasMinimas; }
};
