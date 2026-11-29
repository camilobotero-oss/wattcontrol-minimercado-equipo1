# WattControl: minimercado

Gestor de energía en C++ para un minimercado ante El Niño 2026. Decide hora por hora qué cargas encender o aplazar y simula una semana real con los precios de bolsa de XM del 21 al 27 de septiembre de 2026.

Programación Orientada a Objetos (PREICA2602B020043), IU Digital de Antioquia, 2026-2. Trabajo individual de Camilo Botero Ortiz.

- Tag `ea2`: Evidencia 2 (clases, herencia, polimorfismo y un día simulado)
- Tag `ea3`: Evidencia 3 (archivos .h, funciones, sobrecarga, matrices y la semana real)

## Compilar y ejecutar

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o wattcontrol.exe
./wattcontrol.exe
```

## Archivos

| Archivo | Contenido |
|---|---|
| `configuracion.h` | Librerías, `#define` y constantes del negocio |
| `funciones.h` | Funciones propias, con `costo()` y `pedirNumero()` sobrecargadas |
| `Carga.h`, `CargaCritica.h`, `CargaAplazable.h` | Clase abstracta y sus hijas |
| `Medidor.h` | Medidor de kWh y costo |
| `Mercado.h` | Matriz `PRECIOS[7][24]` |
| `Negocio.h` | Reglas, matriz `costos[7][24]`, semana y reporte |
| `main.cpp` | Menú |

## Resultado de la semana real

Con gestor $472.808, sin gestor $894.448: ahorro de $421.640 a la semana (47,1 %) y unos $1.686.562 al mes.

Las pruebas se ejecutan con `node pruebas/ejecutar_pruebas.js`. El diagrama está en [docs/diagrama_clases.png](docs/diagrama_clases.png) y el informe en [Botero_Camilo_EA3_WattControl.pdf](Botero_Camilo_EA3_WattControl.pdf).
