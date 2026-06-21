#include <iostream>
#include <chrono>
#include <thread>
#include <conio.h>
// #include "Estructuras.h"
// #include "MotorJuego.h"

// Variable de control global (o dentro del struct ControlJuego que definimos antes)
bool juegoEnEjecucion = true;

// ==========================================
// ABSTRACCIÓN DE FUNCIONES DEL MOTOR
// (Estas funciones irán en MotorJuego.cpp más adelante)
// ==========================================

void ProcesarEntrada() {
    if (_kbhit()) {
        char tecla = _getch();

        const int LIMITE_IZQ = 0;
        const int LIMITE_DER = 80; 
        const int LIMITE_SUP = 0;
        const int LIMITE_INF = 40;

        // Al evaluar, verificamos la tecla Y que no estemos tocando el borde
        if ((tecla == 'w' || tecla == 'W') && Jugador.y > LIMITE_SUP) {
            Jugador.y--;
        }
        else if ((tecla == 's' || tecla == 'S') && Jugador.y < LIMITE_INF) {
            Jugador.y++;
        }
        else if ((tecla == 'a' || tecla == 'A') && Jugador.x > LIMITE_IZQ) {
            Jugador.x--;
        }
        else if ((tecla == 'd' || tecla == 'D') && Jugador.x < LIMITE_DER) {
            // Nota: Si tu nave mide 6 caracteres de ancho, el límite sería (LIMITE_DER - 6)
            Jugador.x++;
        }
        else if (tecla == ' ') {
            DispararProyectil();
        }
    }
}
    
void ActualizarFisica() {
    // Aquí moveremos las naves, calcularemos colisiones y reduciremos HP (Fase 3)
}

void RenderizarPantalla() {
    // 1. Mover el cursor al inicio (0,0) usando secuencias ANSI
    std::cout << "\033[H";

    // 2. Dibujar todo el tablero actualizado (T2.3)
    // ...
}

// ==========================================
// FUNCIÓN PRINCIPAL (GAME LOOP)
// ==========================================

int main() {
    // Limpieza inicial de la consola
    std::cout << "\033[2J";

    while (juegoEnEjecucion) {
        // FASE 1: ENTRADA (Input)
        ProcesarEntrada();

        // FASE 2: PROCESAMIENTO (Update/Lógica)
        ActualizarFisica();

        // FASE 3: DIBUJADO (Render)
        RenderizarPantalla();

        // FASE 4: CONTROL DE FOTOGRAMAS (FPS)
        // Pausa el hilo de ejecución por 33 milisegundos (aprox 30 FPS)
        std::this_thread::sleep_for(std::chrono::milliseconds(33));
    }

    // Pantalla de Game Over o Victoria
    std::cout << "Fin de la transmision espacial." << std::endl;

    return 0;
}