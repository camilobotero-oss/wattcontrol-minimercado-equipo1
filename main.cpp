// main.cpp - WattControl v3 para el minimercado
#include "CargaCritica.h"
#include "CargaAplazable.h"
#include "Negocio.h"

int mostrarMenu() {
    cout << endl << "===== WattControl v3 - Minimercado =====" << endl;
    cout << "1. Ingresar lectura manual (hora, precio, embalses)" << endl;
    cout << "2. Evaluar decision de cada carga" << endl;
    cout << "3. Simular un dia de la semana real" << endl;
    cout << "4. Ver resumen del ultimo dia" << endl;
    cout << "5. Simular la semana real" << endl;
    cout << "6. Ver reporte semanal" << endl;
    cout << "0. Salir" << endl;
    cout << "Opcion: ";
    int opcion;
    cin >> opcion;
    if (!lecturaCorrecta()) opcion = -1;
    return opcion;
}

int main() {
    cout << "===== WattControl v3 =====" << endl;
    string nombreNegocio = pedirNombre("Nombre del negocio: ");
    string responsable = pedirNombre("Nombre del responsable: ");

    Mercado mercado(EMBALSES_INICIAL);
    CargaCritica refrigeradores("Refrigeradores", POTENCIA_REFRIGERADORES);
    CargaAplazable aire("Aire acondicionado", POTENCIA_AIRE, HORAS_MIN_AIRE);
    CargaAplazable calentador("Calentador de agua", POTENCIA_CALENTADOR, HORAS_MIN_CALENTADOR);

    Negocio negocio(nombreNegocio, responsable, &mercado);
    negocio.agregarCarga(&refrigeradores);
    negocio.agregarCarga(&aire);
    negocio.agregarCarga(&calentador);
    negocio.mostrar();

    int hora = HORA_EJEMPLO;
    float precio = PRECIO_EJEMPLO;
    float embalses = EMBALSES_INICIAL;
    int opcion;

    do {
        opcion = mostrarMenu();
        switch (opcion) {
        case 1:
            hora = pedirNumero("Hora", HORA_MINIMA, HORA_MAXIMA);
            precio = pedirNumero("Precio de bolsa (COP/kWh)", PRECIO_MINIMO, PRECIO_MAXIMO);
            embalses = pedirNumero("Embalses (%)", EMBALSES_MINIMO, EMBALSES_MAXIMO);
            mercado.setNivelEmbalses(embalses);
            cout << "Lectura guardada." << endl;
            break;
        case 2:
            negocio.evaluar(hora, precio, embalses);
            break;
        case 3:
            negocio.simularDia(pedirNumero("Dia (1 = Lun 21 ... 7 = Dom 27)", 1, DIAS_SEMANA) - 1);
            break;
        case 4:
            negocio.resumenDia();
            break;
        case 5:
            negocio.simularSemana();
            break;
        case 6:
            negocio.reporteSemanal();
            break;
        case 0:
            cout << "Hasta luego." << endl;
            break;
        default:
            cout << "Opcion invalida." << endl;
        }
        if (opcion != 0) {
            cout << endl << "Presione Enter para continuar...";
            cin.get();
        }
    } while (opcion != 0);

    return 0;
}
