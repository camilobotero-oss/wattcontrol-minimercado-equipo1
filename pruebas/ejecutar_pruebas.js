// Ejecuta wattcontrol.exe con las entradas de cada prueba y guarda la pantalla.
// Uso: g++ -std=c++17 -Wall -Wextra main.cpp -o wattcontrol.exe  y luego  node pruebas/ejecutar_pruebas.js
const { spawn } = require('child_process');
const fs = require('fs');
const path = require('path');
const exe = path.join(__dirname, '..', 'wattcontrol.exe');
const N = ['Minimercado El Ahorro', 'Camilo Botero'];

const pruebas = {
    p01_nombres: ['', 'ab', 'minimercado', 'Minimercado El Ahorro', 'Ca', 'Camilo Botero', '0'],
    p02_lectura_pico: [...N, '1', '25', '19', '-5', 'abc', '500', '150', '78', '', '2', '', '0'],
    p03_potencia: [...N, '1', '10', '500', '78', '', '2', '', '0'],
    p04_dia: [...N, '3', '9', '1', '', '4', '', '0'],
    p05_semana: [...N, '6', '', '5', '', '0'],
    p06_semana_embalses_bajos: [...N, '1', '12', '500', '35', '', '5', '', '0'],
    p07_menu: [...N, '4', '', '9', '', 'x', '', '0'],
};

function ejecutar(nombre, entradas) {
    return new Promise((resolve) => {
        const programa = spawn(exe);
        let pantalla = '', espera = null, i = 0;
        programa.stdout.on('data', (datos) => {
            pantalla += datos.toString();
            clearTimeout(espera);
            espera = setTimeout(() => {
                if (i < entradas.length) {
                    pantalla += entradas[i] + '\n';
                    programa.stdin.write(entradas[i] + '\n');
                    i++;
                }
            }, 40);
        });
        programa.on('close', (codigo) => {
            clearTimeout(espera);
            fs.writeFileSync(path.join(__dirname, nombre + '.txt'), pantalla);
            console.log(nombre, 'codigo de salida', codigo);
            resolve();
        });
    });
}

(async () => {
    for (const nombre of Object.keys(pruebas)) await ejecutar(nombre, pruebas[nombre]);
})();
