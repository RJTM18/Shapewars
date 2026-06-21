// Estructuras.h

// 1. Enumeradores para identificar el tipo de nave y su alianza actual
enum TipoFigura { FIGURA_TRIANGULO, FIGURA_CIRCULO, FIGURA_CUADRADO }; //con valores intrisecos 0, 1 y 2
enum RolFaccion { ROL_JUGADOR, ROL_ALIADO, ROL_ENEMIGO }; //porque enum comienza desde cero

// 2. Estructura unificada para todas las naves (Jugador y Enemigos)
struct Entidad {
    float x, y;             // Coordenadas espaciales bidimensionales
    float velocidadY;       // Velocidad de desplazamiento vertical
    int hp;                 // Puntos de salud de la nave
    TipoFigura figura;      // Identificador de la figura para colisiones y arte
    RolFaccion rol;         // Rol político actual de la entidad (cambia por nivel)
    bool activo;            // Flag de estado activo/inactivo en la memoria
};

// 3. Estructura para los proyectiles
struct Projectile {
    float x, y;             // Posición actual de la bala
    float velocidadY;       // Velocidad a la que viaja
    int dmg;                // Daño que inflige
    bool activo;            // Para saber si debe renderizarse o ser borrado de la memoria
};

// 4. Variables de control del loop
struct ControlJuego {
    bool juegoEnEjecucion;  // Mantiene el bucle principal (while) activo
    int nivelActual;        // Rastrear si estás en el nivel 1, 2 o 3
    int enemigosRestantes;  // Contador para saber cuándo termina la oleada
};