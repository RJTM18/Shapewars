// ==========================================
// VARIABLES GLOBALES DE MEMORIA DINÁMICA
// ==========================================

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