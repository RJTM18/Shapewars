#ifndef MOTORJUEGO_H
#define MOTORJUEGO_H

#include "Estructuras.h"

// 1. Declarar la existencia de las variables globales para que otros archivos las vean
// Usamos 'extern' para indicar que estas variables existen, pero se definen en el .cpp
extern const int MAX_ENTIDADES;
extern const int MAX_PROYECTILES;
extern Entidad** listaEntidades;
extern Projectile** listaProyectiles;

// 2. Firmas de las funciones del motor (Solo la declaración, sin llaves {})
void InicializarMemoria();
void DispararProyectil();
void InstanciarNaveEnemiga(float posX, float posY, TipoFigura figura, RolFaccion rol);
void DesinstanciarEntidad(int indice);
void DesinstanciarProyectil(int indice);
void LimpiarMemoriaFueraDePantalla();
void GenerarNaveAleatoria(TipoFigura figura, RolFaccion rol);
void DispararProyectilEnemigo(float origenX, float origenY);
void ActualizarIAEnemiga();

#endif