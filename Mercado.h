// Mercado.h - precios de la semana real y nivel de los embalses (asociacion)
#pragma once
#include "configuracion.h"
#include "funciones.h"

class Mercado {
private:
    float nivelEmbalses;

public:
    // Precios de bolsa de XM, 21 al 27 de septiembre de 2026 (COP/kWh)
    // fila = dia, columna = hora
    static constexpr float PRECIOS[DIAS_SEMANA][HORAS_DIA] = {
        {398,398,461,502,502,511,511,502,511,502,511,565,565,565,596,596,753,753,1093,1093,884,753,596,565},
        {415,415,421,499,499,538,538,510,499,499,538,573,538,573,661,712,1040,712,1611,837,860,712,661,661},
        {463,465,465,465,465,467,465,467,465,465,465,465,465,465,504,648,656,656,1612,1273,940,656,648,580},
        {569,569,569,569,569,569,569,569,569,495,569,569,569,569,712,712,712,712,1601,1601,928,712,712,712},
        {526,526,526,526,526,537,537,642,537,537,537,642,537,970,970,970,970,970,1603,1603,970,970,970,833},
        {584,584,598,603,603,640,640,603,598,598,598,705,705,705,705,705,705,705,1602,751,705,705,640,598},
        {456,570,518,609,609,609,570,456,456,456,456,456,456,456,609,609,641,644,890,890,890,817,644,620}
    };

    Mercado(float nivel) {
        nivelEmbalses = nivel;
    }

    float precio(int dia, int hora) {
        return PRECIOS[dia][hora];
    }

    float promedioDia(int dia) {
        return promedio(PRECIOS[dia], HORAS_DIA);
    }

    int horaMasCara(int dia) {
        return posicionMayor(PRECIOS[dia], HORAS_DIA);
    }

    float getNivelEmbalses() { return nivelEmbalses; }
    void setNivelEmbalses(float nivel) { nivelEmbalses = nivel; }
};
