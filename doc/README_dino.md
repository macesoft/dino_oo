# README_dino — Dino Game

## Propósito

Clon del juego Dino de Google Chrome implementado en C++17 orientado a objetos, usando la librería `ncurses` para renderizado en terminal ANSI. El jugador controla un dinosaurio que debe saltar sobre cactos para sobrevivir el mayor tiempo posible.

---

## Resumen funcional

- Dinosaurio animado con salto parabólico suave.
- Dos tipos de obstáculos generados aleatoriamente: cacto pequeño (3×3) y cacto alto (4×5).
- Nubes decorativas que se desplazan en el fondo.
- Puntuación basada en tiempo de supervivencia.
- Velocidad ajustable en tiempo real con `+` y `-`.
- Detección de colisión por AABB con hitboxes reducidas para mayor justicia.
- Banner de Game Over con opción de reiniciar sin salir.

---

## Dependencias

| Dependencia   | Versión mínima | Instalación                         |
|---------------|---------------|-------------------------------------|
| g++           | 9.0           | `sudo apt-get install g++`          |
| libncurses    | 6.x           | `sudo apt-get install libncurses-dev` |
| make          | 4.x           | `sudo apt-get install make`         |

---

## Instalación

```bash
sudo apt-get install g++ libncurses-dev make
```

---

## Compilación

```bash
cd dino_oo/
make
```

El binario `dino` se genera en la raíz del proyecto. Los objetos intermedios se depositan en `obj/` (espejando la estructura de `src/`).

Para limpiar artefactos:

```bash
make clean
```

---

## Ejecución

```bash
./dino
```

Requiere una terminal con soporte ANSI de al menos **80 × 24** caracteres. Si la terminal es demasiado pequeña, el juego puede mostrar artefactos visuales.

---

## Controles

| Tecla         | Acción                          |
|---------------|---------------------------------|
| `SPACE` / `↑` | Saltar (o reiniciar tras muerte)|
| `+` / `=`     | Aumentar velocidad              |
| `-`           | Reducir velocidad               |
| `X` / `ESC`   | Salir                           |

---

## Configuración

Todos los parámetros ajustables se encuentran en `include/config/constants.h`:

| Constante      | Valor por defecto | Descripción                              |
|----------------|:-----------------:|------------------------------------------|
| `INIT_DELAY`   | 80 ms             | Velocidad inicial (ms por frame)         |
| `MIN_DELAY`    | 20 ms             | Velocidad máxima alcanzable              |
| `MAX_DELAY`    | 200 ms            | Velocidad mínima alcanzable              |
| `SPEED_STEP`   | 10 ms             | Incremento por pulsación de +/-          |
| `JUMP_PEAK`    | 6 filas           | Altura máxima del salto                  |
| `JUMP_TOTAL`   | 16 frames         | Duración total del arco de salto         |
| `OBS_MIN_GAP`  | 30 frames         | Distancia mínima entre cactos            |
| `TALL_RATIO`   | 3                 | 1 de cada N cactos es alto               |

---

## Arquitectura

```
dino_oo/
├── include/
│   ├── config/
│   │   ├── constants.h        — parámetros constexpr
│   │   └── sprites.h          — arte ASCII (solo leído por Renderer)
│   ├── entities/
│   │   ├── Dino.h             — jugador: físicas y animación
│   │   ├── Cactus.h           — obstáculo con tipo y geometría
│   │   ├── Cloud.h            — nube decorativa
│   │   └── ObstacleManager.h  — colecciones + spawn + pruning
│   ├── core/
│   │   ├── GameState.h        — POD compartido: score, frame, delayMs, dead
│   │   ├── CollisionDetector.h— AABB estático sin dependencias cruzadas
│   │   └── Game.h             — loop principal y coordinación
│   └── rendering/
│       └── Renderer.h         — único dueño de las llamadas ncurses
├── src/                       — implementaciones (espeja include/)
├── obj/                       — objetos compilados (generado por make)
└── doc/
    └── README_dino.md
```

### Principios de diseño

- **Solo `Renderer.cpp` y `Game.cpp` incluyen `<ncurses.h>`** — el resto es portable.
- **`CollisionDetector`** es una clase estática sin estado para evitar acoplamiento cruzado entre `Dino` y `Cactus`.
- **`ObstacleManager`** encapsula toda la aleatoriedad; `Game` nunca llama `rand()`.
- **`GameState`** es un struct POD pasado por referencia para que `Renderer` acceda al HUD sin acoplarse a `Game`.

### Fórmula de salto

El offset vertical en cada frame sigue una curva parabólica:

```
offset(f) = JUMP_PEAK × 4 × t × (1 − t),   t = f / JUMP_TOTAL
```

---

## Notas técnicas

- Loop no bloqueante: `nodelay(stdscr, TRUE)` + `napms(delayMs)` por frame.
- Las hitboxes de dino y cactos están reducidas 1 columna por lado respecto al sprite.
- `ObstacleManager` es move-assignable por diseño para permitir su reinicialización en `Game::Game()` tras obtener las dimensiones reales del terminal.

---

## Limitaciones

- No hay dificultad progresiva automática; la velocidad solo varía por acción del jugador.
- No se persiste la puntuación máxima entre partidas.
- No hay soporte para redimensionamiento de terminal en tiempo de ejecución (`SIGWINCH`).
