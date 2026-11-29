// CargaCritica.h - hereda de Carga, nunca se apaga
#pragma once
#include "Carga.h"

class CargaCritica : public Carga {
public:
    CargaCritica(string n, float p) : Carga(n, p) {}

    // Regla 1: siempre encendida
    bool debeEncender(int hora, float precio, float embalses) override {
        (void)hora; (void)precio; (void)embalses;
        return true;
    }
};
