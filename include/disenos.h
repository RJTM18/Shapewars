// Disenos.h
#ifndef DISENOS_H
#define DISENOS_H

#include <string>

// ==========================================
// 1. DIMENSIONES SIMÉTRICAS (Regla T1.3)
// ==========================================
// Definir una altura constante garantiza que el motor de renderizado 
// trate a todas las naves por igual y el jugador solo distinga la silueta.
const int ALTO_NAVE = 3; 
const int ALTO_PLANETA_TRIANGULO = 5;
const int ALTO_PLANETA_CUADRADO = 3;
const int ALTO_PLANETA_CIRCULAR = 3;

// ==========================================
// 2. DISEÑOS DE NAVES (Jugador y Enemigos/Aliados)
// ==========================================
// Nota: En C++, el carácter '\' es especial. Para imprimirlo, debes escribir '\\'.

const std::string NAVE_TRIANGULAR[ALTO_NAVE] = {
   R"(   ^   )" 
   R"( / ▲ \ )"
   R"(˙¯¯¯¯¯˙)" 
};

const std::string NAVE_CUADRADA[ALTO_NAVE] = {
    " .__. ",
    " |■■| ",
    " ˙¯¯˙ "
};

const std::string NAVE_CIRCULAR[ALTO_NAVE] = {
    " .__. ",
    " (  ) ",
    " ˙¯¯˙ "
};

// ==========================================
// 3. DISEÑOS DE PLANETAS (Hito 1)
// ==========================================

const std::string PLANETA_TRIANGULAR[ALTO_PLANETA_TRIANGULO] = {
    "      / \\     ",
    "    /▲▲\\    ",
    "   /▲/\\▲\\   ",
    "  /▲/[]\\▲\\  ",
    " /▲▲▲▲▲▲\\ /▲▲▲▲▲▲▲\\"
};

const std::string PLANETA_CUADRADO[ALTO_PLANETA_CUADRADO] = {
    "+----------+    +----------+",
    "|■  []   ■ |    |■  [##] ■ |",
    "[H][H]  ||■     [H][H]  ||■ "
};

const std::string PLANETA_CIRCULAR[ALTO_PLANETA_CIRCULAR] = {
    "   .-~~~-.   ",
    " / o   o \\ | (( ○ )) |",
    " \\  ~~~  /   '-----' "
};

#endif