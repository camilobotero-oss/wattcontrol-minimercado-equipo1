// Negocio.h - reune las cargas, el medidor y el mercado, y simula
#pragma once
#include "Carga.h"
#include "Medidor.h"
#include "Mercado.h"

class Negocio {
private:
    string nombre;
    string responsable;
    Medidor medidor;            // composicion
    Carga* cargas[MAX_CARGAS];  // agregacion
    int numCargas;
    Mercado* mercado;           // asociacion

    // Ultimo dia simulado
    int diaSimulado;
    int horasSimuladas, fallas, alertasPotencia, turnosCedidos;
    bool emergencia;
    int horaEmergencia;
    bool hayDia;

    // Semana
    float costos[DIAS_SEMANA][HORAS_DIA];
    float costosSin[DIAS_SEMANA][HORAS_DIA];
    int horasDia[DIAS_SEMANA][MAX_CARGAS];
    bool emergenciaDia[DIAS_SEMANA];
    int fallasSemana;
    float kwhSemanaCon, kwhSemanaSin;
    bool haySemana;

    float potenciaInstalada() {
        float total = 0;
        for (int i = 0; i < numCargas; i++) total += cargas[i]->getPotencia();
        return total;
    }

    float potenciaEncendida() {
        float total = 0;
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->estaEncendida()) total += cargas[i]->getPotencia();
        }
        return total;
    }

    // Polimorfismo: el mismo ciclo le pregunta a todas las cargas
    void decidirCargas(int hora, float precio, float embalses) {
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->debeEncender(hora, precio, embalses)) cargas[i]->encender();
            else cargas[i]->apagar();
        }
    }

    void dejarSoloCritica() {
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->esAplazable()) cargas[i]->apagar();
            else cargas[i]->encender();
        }
    }

    // La aplazable que ya cumplio sus horas le cede el turno a la que no
    Carga* cederTurno() {
        if (potenciaEncendida() <= POTENCIA_CONTRATADA) return nullptr;
        bool hayPendiente = false;
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->estaEncendida() && cargas[i]->faltanHoras()) hayPendiente = true;
        }
        if (!hayPendiente) return nullptr;
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->esAplazable() && cargas[i]->estaEncendida() && !cargas[i]->faltanHoras()) {
                cargas[i]->apagar();
                return cargas[i];
            }
        }
        return nullptr;
    }

    // Regla 6: si se pasa de la potencia contratada, apaga la aplazable mas grande
    Carga* aplicarRegla6() {
        if (potenciaEncendida() <= POTENCIA_CONTRATADA) return nullptr;
        Carga* mayor = nullptr;
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->esAplazable() && cargas[i]->estaEncendida()) {
                if (mayor == nullptr || cargas[i]->getPotencia() > mayor->getPotencia()) mayor = cargas[i];
            }
        }
        if (mayor != nullptr) mayor->apagar();
        return mayor;
    }

    void empezarDia() {
        medidor.reiniciar();
        for (int i = 0; i < numCargas; i++) cargas[i]->reiniciarDia();
        horasSimuladas = 0; fallas = 0; alertasPotencia = 0; turnosCedidos = 0;
        emergencia = false;
    }

    void cerrarHora(float precio) {
        for (int i = 0; i < numCargas; i++) cargas[i]->registrarHora();
        medidor.registrarConGestor(potenciaEncendida(), precio);
        medidor.registrarSinGestor(potenciaInstalada(), precio);
        horasSimuladas++;
    }

    // Opera una hora con las reglas de la EA2. Devuelve HORA_NORMAL, HORA_FALLA o HORA_EMERGENCIA
    int operarHora(int dia, int hora, Carga*& apagada, Carga*& cedio) {
        apagada = nullptr;
        cedio = nullptr;
        float precio = mercado->precio(dia, hora);
        float embalses = mercado->getNivelEmbalses();

        if (rand() % FALLA_CADA == 0) {
            dejarSoloCritica();
            cerrarHora(precio);
            fallas++;
            return HORA_FALLA;
        }
        if (precio > PRECIO_EMERGENCIA && embalses < NIVEL_ALERTA_EMBALSES) {
            emergencia = true;
            horaEmergencia = hora;
            return HORA_EMERGENCIA;
        }
        decidirCargas(hora, precio, embalses);
        cedio = cederTurno();
        if (cedio != nullptr) turnosCedidos++;
        apagada = aplicarRegla6();
        if (apagada != nullptr) alertasPotencia++;
        cerrarHora(precio);
        return HORA_NORMAL;
    }

    // Letra para el mapa de la semana: la inicial de la aplazable encendida
    char letraHora() {
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->esAplazable() && cargas[i]->estaEncendida()) return cargas[i]->getNombre().at(0);
        }
        return '-';
    }

    void mostrarProduccionIncompleta() {
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->faltanHoras()) {
                cout << "ALERTA: produccion incompleta - " << cargas[i]->getNombre() << ": "
                     << cargas[i]->getHorasUso() << " h de " << cargas[i]->getHorasMinimas() << " h" << endl;
            }
        }
    }

    void alertaEmbalses() {
        if (mercado->getNivelEmbalses() < NIVEL_ALERTA_EMBALSES) {
            cout << fixed << setprecision(0) << "ALERTA: embalses al " << mercado->getNivelEmbalses()
                 << " %: riesgo de racionamiento, solo funciona la carga critica" << endl;
        }
    }

public:
    Negocio(string n, string r, Mercado* m) : medidor() {
        nombre = n;
        responsable = r;
        mercado = m;
        numCargas = 0;
        diaSimulado = 0;
        horasSimuladas = 0; fallas = 0; alertasPotencia = 0; turnosCedidos = 0;
        emergencia = false;
        horaEmergencia = 0;
        hayDia = false;
        haySemana = false;
        fallasSemana = 0;
        kwhSemanaCon = 0; kwhSemanaSin = 0;
    }

    void agregarCarga(Carga* c) {
        if (numCargas < MAX_CARGAS) {
            cargas[numCargas] = c;
            numCargas++;
        }
    }

    void mostrar() {
        cout << fixed << setprecision(1);
        cout << nombre << " | responsable: " << responsable
             << " | potencia contratada: " << POTENCIA_CONTRATADA << " kW" << endl;
        for (int i = 0; i < numCargas; i++) {
            cout << "  " << cargas[i]->getNombre() << " (" << cargas[i]->getPotencia() << " kW, "
                 << (cargas[i]->esAplazable() ? "aplazable" : "critica") << ")" << endl;
        }
    }

    // Opcion 2
    void evaluar(int hora, float precio, float embalses) {
        cout << fixed << setprecision(0) << "Hora " << hora << " | precio " << precio
             << " | embalses " << embalses << " %" << endl;
        decidirCargas(hora, precio, embalses);
        for (int i = 0; i < numCargas; i++) {
            cout << "  " << setw(22) << left << cargas[i]->getNombre() << right
                 << (cargas[i]->estaEncendida() ? "ENCENDER" : "APLAZAR") << endl;
        }
        if (embalses < NIVEL_ALERTA_EMBALSES) cout << "ALERTA: riesgo de racionamiento" << endl;
        if (hora >= PICO_INICIO && hora <= PICO_FIN) cout << "Hora pico: se aplazan las cargas aplazables" << endl;
        if (precio > PRECIO_CARO) cout << "Energia cara: se aplazan las cargas aplazables" << endl;

        cout << setprecision(1);
        float pedida = potenciaEncendida();
        Carga* apagada = aplicarRegla6();
        if (apagada != nullptr) {
            cout << "ALERTA: " << pedida << " kW superan los " << POTENCIA_CONTRATADA
                 << " kW contratados. Se apaga " << apagada->getNombre() << endl;
        }
        cout << "Potencia encendida: " << potenciaEncendida() << " kW" << endl;
    }

    // Opcion 3: un dia de la semana real, hora por hora
    void simularDia(int dia) {
        srand(SEMILLA + dia);
        empezarDia();
        diaSimulado = dia;
        hayDia = true;

        cout << fixed << setprecision(0) << "Dia " << NOMBRES_DIAS[dia] << endl;
        alertaEmbalses();
        cout << setw(5) << "Hora" << setw(8) << "Precio";
        for (int i = 0; i < numCargas; i++) cout << setw(12) << cargas[i]->getNombre().substr(0, LETRAS_COLUMNA);
        cout << setw(6) << "kW" << setw(8) << "Costo" << endl;

        for (int h = 0; h < HORAS_DIA; h++) {
            Carga* apagada;
            Carga* cedio;
            int estado = operarHora(dia, h, apagada, cedio);
            if (estado == HORA_FALLA) {
                cout << setw(5) << h << setw(8) << "--" << "  falla de lectura: solo la carga critica" << endl;
                continue;
            }
            if (estado == HORA_EMERGENCIA) {
                cout << setw(5) << h << setw(8) << mercado->precio(dia, h)
                     << "  EMERGENCIA DE RACIONAMIENTO: termina la simulacion" << endl;
                break;
            }
            cout << setw(5) << h << setw(8) << mercado->precio(dia, h);
            for (int i = 0; i < numCargas; i++) cout << setw(12) << (cargas[i]->estaEncendida() ? "ON" : "off");
            cout << setw(6) << setprecision(1) << potenciaEncendida()
                 << setw(8) << setprecision(0) << costo(potenciaEncendida(), mercado->precio(dia, h));
            if (apagada != nullptr) cout << "  ALERTA potencia: apaga " << apagada->getNombre();
            if (cedio != nullptr) cout << "  turno: cede " << cedio->getNombre();
            cout << endl;
        }
        mostrarProduccionIncompleta();
    }

    // Opcion 4
    void resumenDia() {
        if (!hayDia) {
            cout << "Primero simule un dia con la opcion 3." << endl;
            return;
        }
        cout << fixed << setprecision(1);
        cout << nombre << " - " << NOMBRES_DIAS[diaSimulado] << endl;
        cout << "Horas simuladas: " << horasSimuladas << " de " << HORAS_DIA << " | fallas: " << fallas
             << " | alertas de potencia: " << alertasPotencia << " | turnos cedidos: " << turnosCedidos << endl;
        if (emergencia) cout << "EMERGENCIA DE RACIONAMIENTO a las " << horaEmergencia << " h" << endl;
        for (int i = 0; i < numCargas; i++) {
            cout << "  " << setw(22) << left << cargas[i]->getNombre() << right
                 << setw(3) << cargas[i]->getHorasUso() << " h" << setw(8) << cargas[i]->kwhUsados() << " kWh" << endl;
        }
        float con = medidor.getCostoConGestor();
        float sin = medidor.getCostoSinGestor();
        cout << setprecision(0);
        cout << "Costo con gestor: $" << con << endl;
        cout << "Costo sin gestor: $" << sin << endl;
        cout << "Ahorro: $" << sin - con << " (" << setprecision(1) << porcentajeAhorro(sin, con) << " %)" << endl;
        mostrarProduccionIncompleta();
    }

    // Opcion 5: la semana real con dos for anidados (7 dias x 24 horas)
    void simularSemana() {
        srand(SEMILLA);
        fallasSemana = 0;
        kwhSemanaCon = 0;
        kwhSemanaSin = 0;
        alertaEmbalses();
        cout << "Mapa de la semana (A = aire, C = calentador, - = solo refrigeradores, x = falla, ! = emergencia)" << endl;
        cout << "         0         1         2   " << endl;
        cout << "         012345678901234567890123" << endl;

        for (int d = 0; d < DIAS_SEMANA; d++) {
            empezarDia();
            emergenciaDia[d] = false;
            for (int h = 0; h < HORAS_DIA; h++) {
                costos[d][h] = 0;
                costosSin[d][h] = 0;
            }
            cout << NOMBRES_DIAS[d] << "   ";

            for (int h = 0; h < HORAS_DIA; h++) {
                Carga* apagada;
                Carga* cedio;
                int estado = operarHora(d, h, apagada, cedio);
                if (estado == HORA_EMERGENCIA) {
                    emergenciaDia[d] = true;
                    cout << '!';
                    break;
                }
                float precio = mercado->precio(d, h);
                costos[d][h] = costo(potenciaEncendida(), precio);
                costosSin[d][h] = costo(potenciaInstalada(), precio);
                if (estado == HORA_FALLA) {
                    cout << 'x';
                    continue;
                }
                cout << letraHora();
            }
            cout << endl;

            for (int i = 0; i < numCargas; i++) horasDia[d][i] = cargas[i]->getHorasUso();
            fallasSemana += fallas;
            kwhSemanaCon += medidor.getKwhConGestor();
            kwhSemanaSin += medidor.getKwhSinGestor();
        }
        haySemana = true;
        cout << endl;
        reporteSemanal();
    }

    // Opcion 6: reporte para el dueno
    void reporteSemanal() {
        if (!haySemana) {
            cout << "Primero simule la semana con la opcion 5." << endl;
            return;
        }
        float costoDia[DIAS_SEMANA], costoSinDia[DIAS_SEMANA];
        for (int d = 0; d < DIAS_SEMANA; d++) {
            costoDia[d] = costo(costos[d], HORAS_DIA);
            costoSinDia[d] = costo(costosSin[d], HORAS_DIA);
        }

        cout << fixed << setprecision(0);
        cout << "REPORTE SEMANAL - " << nombre << " (responsable: " << responsable << ")" << endl;
        cout << setw(7) << "Dia" << setw(12) << "Con gestor" << setw(12) << "Sin gestor"
             << setw(10) << "Ahorro" << setw(8) << "Ahorro%";
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->esAplazable()) cout << setw(12) << cargas[i]->getNombre().substr(0, LETRAS_COLUMNA);
        }
        cout << endl;
        for (int d = 0; d < DIAS_SEMANA; d++) {
            cout << setw(7) << NOMBRES_DIAS[d] << setw(12) << costoDia[d] << setw(12) << costoSinDia[d]
                 << setw(10) << costoSinDia[d] - costoDia[d]
                 << setw(7) << setprecision(1) << porcentajeAhorro(costoSinDia[d], costoDia[d]) << "%" << setprecision(0);
            for (int i = 0; i < numCargas; i++) {
                if (cargas[i]->esAplazable()) cout << setw(10) << horasDia[d][i] << " h";
            }
            if (emergenciaDia[d]) cout << "  emergencia";
            cout << endl;
        }

        // Dia mas caro
        int diaCaro = posicionMayor(costoDia, DIAS_SEMANA);
        cout << endl << "Dia mas caro: " << NOMBRES_DIAS[diaCaro] << " ($" << costoDia[diaCaro] << ")" << endl;

        // Hora mas cara de la semana (en la matriz de costos)
        int dHora = 0, hHora = 0;
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) {
                if (costos[d][h] > costos[dHora][hHora]) {
                    dHora = d;
                    hHora = h;
                }
            }
        }
        cout << "Hora mas cara de la semana: " << NOMBRES_DIAS[dHora] << " a las " << hHora << " h ($"
             << costos[dHora][hHora] << ", precio " << mercado->precio(dHora, hHora) << " COP/kWh)" << endl;

        // Hora con el precio de bolsa mas alto
        int dPrecio = 0;
        for (int d = 1; d < DIAS_SEMANA; d++) {
            if (mercado->precio(d, mercado->horaMasCara(d)) > mercado->precio(dPrecio, mercado->horaMasCara(dPrecio))) dPrecio = d;
        }
        int hPrecio = mercado->horaMasCara(dPrecio);
        cout << "Precio de bolsa mas alto: " << NOMBRES_DIAS[dPrecio] << " a las " << hPrecio << " h ("
             << mercado->precio(dPrecio, hPrecio) << " COP/kWh)" << endl;

        float totalCon = costo(costoDia, DIAS_SEMANA);
        float totalSin = costo(costoSinDia, DIAS_SEMANA);
        cout << endl << setprecision(1);
        cout << "Energia con gestor: " << kwhSemanaCon << " kWh | sin gestor: " << kwhSemanaSin << " kWh" << endl;
        cout << setprecision(0);
        cout << "Costo semanal con gestor: $" << totalCon << " (promedio diario $" << promedio(costoDia, DIAS_SEMANA) << ")" << endl;
        cout << "Costo semanal sin gestor: $" << totalSin << endl;
        cout << "Ahorro semanal:           $" << totalSin - totalCon << " (" << setprecision(1)
             << porcentajeAhorro(totalSin, totalCon) << " %)" << endl;
        cout << setprecision(0) << "Proyeccion ahorro mensual: $" << (totalSin - totalCon) * SEMANAS_MES
             << " (x" << SEMANAS_MES << " semanas)" << endl;
        cout << "Fallas de lectura en la semana: " << fallasSemana << endl;

        cout << endl << "Dias con las horas minimas cumplidas:" << endl;
        for (int i = 0; i < numCargas; i++) {
            if (!cargas[i]->esAplazable()) continue;
            int dias = 0;
            for (int d = 0; d < DIAS_SEMANA; d++) {
                if (horasDia[d][i] >= cargas[i]->getHorasMinimas()) dias++;
            }
            cout << "  " << setw(22) << left << cargas[i]->getNombre() << right << dias << " de "
                 << DIAS_SEMANA << " dias (minimo " << cargas[i]->getHorasMinimas() << " h)" << endl;
        }
    }
};
