// configuracion.h - librerias, #define y constantes del minimercado
#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <limits>
#include <cctype>

using namespace std;

#define HORAS_DIA 24
#define DIAS_SEMANA 7
#define MAX_CARGAS 5
#define SEMILLA 2026
#define SEMANAS_MES 4

// Cargas del minimercado (kW)
const float POTENCIA_REFRIGERADORES = 2.5;
const float POTENCIA_AIRE = 3.5;
const float POTENCIA_CALENTADOR = 2.0;
const float POTENCIA_CONTRATADA = 7.0;
const float PRECIO_CARO = 800.0;

// Reglas
const int PICO_INICIO = 18;
const int PICO_FIN = 20;
const float NIVEL_ALERTA_EMBALSES = 40.0;
const float PRECIO_EMERGENCIA = 1500.0;
const int HORAS_MIN_AIRE = 8;
const int HORAS_MIN_CALENTADOR = 3;
const int FALLA_CADA = 20;

// Lecturas
const float EMBALSES_INICIAL = 78.0;
const int HORA_MINIMA = 0;
const int HORA_MAXIMA = 23;
const float PRECIO_MINIMO = 1.0;
const float PRECIO_MAXIMO = 5000.0;
const float EMBALSES_MINIMO = 0.0;
const float EMBALSES_MAXIMO = 100.0;
const int HORA_EJEMPLO = 12;
const float PRECIO_EJEMPLO = 500.0;
const int MIN_LETRAS_NOMBRE = 3;

// Resultado de una hora simulada
const int HORA_NORMAL = 0;
const int HORA_FALLA = 1;
const int HORA_EMERGENCIA = 2;

const string NOMBRES_DIAS[DIAS_SEMANA] = {"Lun 21", "Mar 22", "Mie 23", "Jue 24",
                                          "Vie 25", "Sab 26", "Dom 27"};

const int LETRAS_COLUMNA = 10;
