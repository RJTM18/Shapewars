#include <iostream>
#include <chrono>
#include <thread>
#include <conio.h>
#include "Estructuras.h"
#include "diseños.h"
#include "MotorJuego.h" 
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
    // 1. Mover proyectiles y naves, y decidir disparos de la IA
    ActualizarIAEnemiga();

    // 2. Limpiar memoria de elementos que salieron de la pantalla tras moverse
    LimpiarMemoriaFueraDePantalla();

    // (Aquí irá la lógica de Colisiones T3.3 más adelante)
}

void RenderizarPantalla(
    const Entidad& jugador, 
    Entidad** listaEntidades, 
    int maxEntidades, 
    Projectile** listaProyectiles, 
    int maxProyectiles) {
    // 1. Mover el cursor al inicio (0,0) usando secuencias ANSI
    std::cout << "\033[H";

        // 2. Construir el lienzo base vacío (Bordes y fondo) en un solo bloque de texto
        // Esto optimiza el rendimiento de la consola y elimina el parpadeo de refresco
    std::string bufferLienzo = "";
    for (int y = 0; y < LIMITE_INF; ++y) {
        for (int x = 0; x < LIMITE_DER; ++x) {
            if (x == 0 || x == LIMITE_DER - 1) {
                bufferLienzo += "|"; // Bordes laterales del mapa
            }
            else if (y == 0 || y == LIMITE_INF - 1) {
                bufferLienzo += "-"; // Bordes superior e inferior
            }
            else {
                bufferLienzo += " "; // Espacio vacío que borra rastros del frame anterior
            }
        }
		bufferLienzo += "\n"; // Nueva línea al final de cada fila para formar el mapa completo
    }
    std::cout << bufferLienzo;

    // 3. Renderizar al Jugador mediante posicionamiento absoluto de cursor
    if (jugador.activo) {
        // Seleccionar diseño correspondiente usando el enumerador TipoFigura
        const std::string* diseñoNave = NAVE_TRIANGULAR;
        if (jugador.figura == FIGURA_CUADRADO) diseñoNave = NAVE_CUADRADA;
        if (jugador.figura == FIGURA_CIRCULO) diseñoNave = NAVE_CIRCULAR;

        for (int i = 0; i < ALTO_NAVE; ++i) {
            int posY = static_cast<int>(jugador.y) + i;
            int posX = static_cast<int>(jugador.x);

            // Validar que la fila esté dentro de los límites visibles antes de imprimir
            if (posY >= 0 && posY < LIMITE_INF) {
                // Secuencia ANSI: \033[Fila;ColumnaH (Los terminales indexan desde 1)
                std::cout << "\033[" << (posY + 1) << ";" << (posX + 1) << "H" << diseñoNave[i];
            }
        }
    }

    // 4. Renderizar Enemigos y Aliados desde el arreglo dinámico de punteros (Fase 2.4)
    if (listaEntidades != nullptr) {
        for (int i = 0; i < maxEntidades; ++i) {
            if (listaEntidades[i] != nullptr && listaEntidades[i]->activo) {

                const std::string* diseñoEnemigo = NAVE_CIRCULAR;
                if (listaEntidades[i]->figura == FIGURA_TRIANGULO) diseñoEnemigo = NAVE_TRIANGULAR;
                if (listaEntidades[i]->figura == FIGURA_CUADRADO) diseñoEnemigo = NAVE_CUADRADA;

                for (int d = 0; d < ALTO_NAVE; ++d) {
                    int posY = static_cast<int>(listaEntidades[i]->y) + d;
                    int posX = static_cast<int>(listaEntidades[i]->x);

                    if (posY >= 0 && posY < LIMITE_INF) {
                        std::cout << "\033[" << (posY + 1) << ";" << (posX + 1) << "H" << diseñoEnemigo[d];
                    }
                }
            }
        }
    }

    // 5. Renderizar Proyectiles Activos
    if (listaProyectiles != nullptr) {
        for (int i = 0; i < maxProyectiles; ++i) {
            if (listaProyectiles[i].activo) {
                int posY = static_cast<int>(listaProyectiles[i].y);
                int posX = static_cast<int>(listaProyectiles[i].x);

                if (posY >= 0 && posY < LIMITE_INF && posX >= 0 && posX < LIMITE_DER) {
                    std::cout << "\033[" << (posY + 1) << ";" << (posX + 1) << "H" << "|";
                }
            }
        }
    }

    // Ocultar el cursor parpadeante de la consola para mejorar el acabado visual
    std::cout << "\033[?25l" << std::flush;
}


srand(time(NULL)); // Inicializar la semilla de tiempo para generar posiciones aleatorias de enemigos en la Fase 3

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
        RenderizarPantalla(a,b,c,d,e);

        // FASE 4: CONTROL DE FOTOGRAMAS (FPS)
        // Pausa el hilo de ejecución por 33 milisegundos (aprox 30 FPS)
        std::this_thread::sleep_for(std::chrono::milliseconds(33));
    }

    // Pantalla de Game Over o Victoria
    std::cout << "Fin de la transmision espacial." << std::endl;

    return 0;
}