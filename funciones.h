// funciones.h - funciones propias: costos, promedio y lectura de datos
#pragma once
#include "configuracion.h"

// Sobrecarga: costo de una hora
float costo(float kw, float precio) {
    return kw * precio;
}

// Sobrecarga: costo de varias horas (suma un arreglo)
float costo(const float costos[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++) {
        total += costos[i];
    }
    return total;
}

float promedio(const float valores[], int n) {
    if (n == 0) return 0;
    return costo(valores, n) / n;
}

// Devuelve la posicion del valor mas alto
int posicionMayor(const float valores[], int n) {
    int mayor = 0;
    for (int i = 1; i < n; i++) {
        if (valores[i] > valores[mayor]) mayor = i;
    }
    return mayor;
}

float porcentajeAhorro(float costoSin, float costoCon) {
    if (costoSin == 0) return 0;
    return (costoSin - costoCon) / costoSin * 100;
}

// Pide un nombre y lo valida con empty(), length() y at()
string pedirNombre(string mensaje) {
    string texto;
    bool valido;
    do {
        cout << mensaje;
        if (!getline(cin, texto)) exit(0);
        valido = false;
        if (texto.empty()) {
            cout << "  No puede estar vacio." << endl;
        } else if (texto.length() < MIN_LETRAS_NOMBRE) {
            cout << "  Debe tener minimo " << MIN_LETRAS_NOMBRE << " letras." << endl;
        } else if (!isupper(texto.at(0))) {
            cout << "  La primera letra debe ser mayuscula." << endl;
        } else {
            valido = true;
        }
    } while (!valido);
    return texto;
}

// Revisa lo que leyo cin y bota el resto de la linea
bool lecturaCorrecta() {
    bool correcta = !cin.fail() && cin.peek() == '\n';
    if (cin.eof()) exit(0);
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return correcta;
}

// Sobrecarga: pedirNumero para enteros y para decimales
int pedirNumero(string mensaje, int minimo, int maximo) {
    int valor;
    bool valido;
    do {
        cout << mensaje << " (" << minimo << " a " << maximo << "): ";
        cin >> valor;
        valido = lecturaCorrecta() && valor >= minimo && valor <= maximo;
        if (!valido) cout << "  Valor invalido." << endl;
    } while (!valido);
    return valor;
}

float pedirNumero(string mensaje, float minimo, float maximo) {
    float valor;
    bool valido;
    do {
        cout << fixed << setprecision(0);
        cout << mensaje << " (" << minimo << " a " << maximo << "): ";
        cin >> valor;
        valido = lecturaCorrecta() && valor >= minimo && valor <= maximo;
        if (!valido) cout << "  Valor invalido." << endl;
    } while (!valido);
    return valor;
}
