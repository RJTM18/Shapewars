#include <cstdlib> // Necesario para rand() y srand()
#include <ctime>   // Necesario para inicializar la semilla de tiempo
#include "MotorJuego.h" //

// ==========================================
// VARIABLES GLOBALES DE MEMORIA DINÁMICA
// ==========================================
// Las variables ya fueron declaradas como 'extern' en el .h,
// aquí las definimos y asignamos el espacio real en memoria.
const int MAX_ENTIDADES = 200;     // Límite definido en el doc técnico
const int MAX_PROYECTILES = 100;

// Arreglos dinámicos de punteros en el Heap (T2.4 / Sección 5.3)
Entidad** listaEntidades = new Entidad * [MAX_ENTIDADES];
Projectile** listaProyectiles = new Projectile * [MAX_PROYECTILES];

// Función para inicializar los punteros al arrancar el motor
void InicializarMemoria() {
    for (int i = 0; i < MAX_ENTIDADES; i++) {
        listaEntidades[i] = nullptr;
    }
    for (int i = 0; i < MAX_PROYECTILES; i++) {
        listaProyectiles[i] = nullptr;
    }
}

// ==========================================
// RESERVA DE MEMORIA (INSTANCIACIÓN)
// ==========================================

void DispararProyectil() {
    for (int i = 0; i < MAX_PROYECTILES; i++) {
        // Encontrar el primer puntero disponible
        if (listaProyectiles[i] == nullptr) {
            // Reserva dinámica en el Heap
            listaProyectiles[i] = new Projectile();

            // Posicionar la bala basándose en la ubicación del Jugador
            listaProyectiles[i]->x = Jugador.x + 2; // Centrado relativo al diseño
            listaProyectiles[i]->y = Jugador.y - 1; // Un espacio por encima de la nave
            listaProyectiles[i]->velocidadY = -1.0f; // Velocidad negativa para subir en consola
            listaProyectiles[i]->dmg = 1;
            listaProyectiles[i]->activo = true;

            break; // Romper el ciclo para disparar solo 1 bala por pulsación
        }
    }
}

// Plantilla base para cuando inicies la Fase 3 (IA enemiga)
void InstanciarNaveEnemiga(float posX, float posY, TipoFigura figura, RolFaccion rol) {
    for (int i = 0; i < MAX_ENTIDADES; i++) {
        if (listaEntidades[i] == nullptr) {
            listaEntidades[i] = new Entidad();
            listaEntidades[i]->x = posX;
            listaEntidades[i]->y = posY;
            listaEntidades[i]->velocidadY = 0.5f; // Descienden lentamente
            listaEntidades[i]->hp = 1;
            listaEntidades[i]->figura = figura;
            listaEntidades[i]->rol = rol;
            listaEntidades[i]->activo = true;
            break;
        }
    }
}

// ==========================================
// LIBERACIÓN DE MEMORIA (PREVENCIÓN DE LEAKS)
// ==========================================

void DesinstanciarEntidad(int indice) {
    if (listaEntidades[indice] != nullptr) {
        delete listaEntidades[indice];     // Libera la RAM ocupada en el heap
        listaEntidades[indice] = nullptr;  // Reseteo vital para evitar punteros huérfanos
    }
}

void DesinstanciarProyectil(int indice) {
    if (listaProyectiles[indice] != nullptr) {
        delete listaProyectiles[indice];
        listaProyectiles[indice] = nullptr;
    }
}

// Esta función debe llamarse dentro de ActualizarFisica() en cada frame
void LimpiarMemoriaFueraDePantalla() {
    const int LIMITE_SUP = 0;
    const int LIMITE_INF = 40;

    // 1. Limpieza de proyectiles que salen del mapa o impactan
    for (int i = 0; i < MAX_PROYECTILES; i++) {
        if (listaProyectiles[i] != nullptr) {
            if (listaProyectiles[i]->y < LIMITE_SUP || !listaProyectiles[i]->activo) {
                DesinstanciarProyectil(i);
            }
        }
    }

    // 2. Limpieza de enemigos que rebasan el mapa o mueren
    for (int i = 0; i < MAX_ENTIDADES; i++) {
        if (listaEntidades[i] != nullptr) {
            // Condición: Sale por debajo de la pantalla, inactivo, o HP en cero
            if (listaEntidades[i]->y > LIMITE_INF || !listaEntidades[i]->activo || listaEntidades[i]->hp <= 0) {
                DesinstanciarEntidad(i);
            }
        }
    }
}

// ==========================================
// FASE 3: INTELIGENCIA ARTIFICIAL (T3.1)
// ==========================================

// 1. Generador de naves hostiles con posicionamiento aleatorio
void GenerarNaveAleatoria(TipoFigura figura, RolFaccion rol) {
    const int LIMITE_DER = 80; // Límite horizontal del visor de consola

    for (int i = 0; i < MAX_ENTIDADES; i++) {
        // Busca un puntero vacío en el Heap
        if (listaEntidades[i] == nullptr) {
            listaEntidades[i] = new Entidad();

            // Genera una coordenada X aleatoria entre 2 y (LIMITE_DER - 6) para no tocar bordes
            listaEntidades[i]->x = static_cast<float>(rand() % (LIMITE_DER - 8) + 2);
            listaEntidades[i]->y = 0.0f; // Aparecen siempre en el borde superior

            // Descienden paulatinamente con velocidad constante (RF04)
            listaEntidades[i]->velocidadY = 0.15f;

            listaEntidades[i]->hp = 1;
            listaEntidades[i]->figura = figura;
            listaEntidades[i]->rol = rol;
            listaEntidades[i]->activo = true;
            break;
        }
    }
}

// 2. Instanciador de ráfagas para la IA (Disparos descendentes)
void DispararProyectilEnemigo(float origenX, float origenY) {
    for (int i = 0; i < MAX_PROYECTILES; i++) {
        if (listaProyectiles[i] == nullptr) {
            listaProyectiles[i] = new Projectile();

            listaProyectiles[i]->x = origenX + 2; // Centrado relativo al arte ASCII de la nave
            listaProyectiles[i]->y = origenY + 3; // Nace justo debajo de la nave enemiga

            // A diferencia del jugador (que es negativo), la bala enemiga tiene velocidad POSITIVA para bajar
            listaProyectiles[i]->velocidadY = 0.8f;

            listaProyectiles[i]->dmg = 1;
            listaProyectiles[i]->activo = true;
            break;
        }
    }
}

// 3. Motor de actualización de física y toma de decisiones
// Esta función debe llamarse en cada ciclo dentro de ActualizarFisica()
void ActualizarIAEnemiga() {
    // A. Actualizar movimiento y disparos de las naves en pantalla
    for (int i = 0; i < MAX_ENTIDADES; i++) {
        if (listaEntidades[i] != nullptr && listaEntidades[i]->activo) {

            // Rutina de descenso: Se suma la velocidad a la coordenada Y
            listaEntidades[i]->y += listaEntidades[i]->velocidadY;

            // Rutina de ataque: Ráfagas lentas y automáticas
            // Validamos que solo disparen si tienen el rol enemigo asignado
            if (listaEntidades[i]->rol == ROL_ENEMIGO) {
                // Generamos un número entre 0 y 1000
                int probabilidad = rand() % 1000;

                // Aproximadamente 1.5% de probabilidad de disparar por cada frame
                // Esto crea el efecto de "disparos lentos e intermitentes" del RF04
                if (probabilidad < 15) {
                    DispararProyectilEnemigo(listaEntidades[i]->x, listaEntidades[i]->y);
                }
            }
        }
    }

    // B. Actualizar las coordenadas de todos los proyectiles en el aire (Jugador e IA)
    for (int i = 0; i < MAX_PROYECTILES; i++) {
        if (listaProyectiles[i] != nullptr && listaProyectiles[i]->activo) {
            // El motor suma la velocidad. Si es bala del jugador (-1.0) subirá, si es enemiga (+0.8) bajará.
            listaProyectiles[i]->y += listaProyectiles[i]->velocidadY;
        }
    }
}