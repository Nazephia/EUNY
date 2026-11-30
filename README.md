# EUNY

EUNY es un juego de plataformas en desarrollo, creado como proyecto para la materia de **Programación 2**. El personaje puede moverse, saltar y cambiar de animación según su estado.

![Captura del juego](.assets/game.png)

## Estructura del proyecto

El repositorio tiene dos partes principales: el código C++ de la extensión de Godot y el proyecto del juego.

```text
.
├── src/
│   ├── characters/       # Personaje controlable
│   ├── states/           # Máquina de estados y estados del personaje
│   └── register_types.*  # Registro de clases y entrada de la extensión
├── eto-uzhe-ne-ya-/
│   ├── assets/           # Recursos gráficos y de audio
│   ├── scenes/           # Escenas de Godot
│   ├── euny.gdextension  # Configuración de la extensión
│   └── project.godot     # Configuración del proyecto
├── godot-cpp/            # Enlace entre C++ y Godot (submódulo)
└── SConstruct            # Configuración de compilación con SCons
```

La escena del personaje está en [`character.tscn`](eto-uzhe-ne-ya-/scenes/characters/main/character.tscn); ahí se configuran el sprite animado y la colisión. La escena de mundo disponible está en [`main_template_world.tscn`](eto-uzhe-ne-ya-/scenes/world/main%20template%20world/main_template_world.tscn).

## Clases principales

- [`Character`](src/characters/character.h) extiende `CharacterBody2D`. Guarda la velocidad, la fuerza del salto y la gravedad, actualiza el movimiento físico y coordina las animaciones con la máquina de estados. `speed` y `jump_velocity` se exponen al inspector de Godot.
- [`State`](src/states/state.h) define la interfaz común para un estado: entrar, salir y actualizar la lógica y la física.
- [`StateMachine`](src/states/state_machine.h) conserva los estados disponibles y el estado actual. Al cambiar de estado, llama a `exit` en el anterior y a `enter` en el nuevo.
- [`CharacterMovementState`](src/states/states_character/character_state.h) reúne lógica compartida por los estados de movimiento, como leer la dirección, actualizar la velocidad horizontal e intentar saltar.
- [`IdleState`](src/states/states_character/idle_state.h), [`WalkState`](src/states/states_character/walk_state.h) y [`JumpState`](src/states/states_character/jump_state.h) implementan el comportamiento y la animación de reposo, caminata y salto.

## Cómo se aplica la POO

- **Herencia:** `Character` reutiliza el comportamiento de `CharacterBody2D`; los tres estados concretos heredan de `CharacterMovementState`, que a su vez implementa la interfaz `State`.
- **Encapsulamiento:** los atributos del personaje y los detalles internos de la máquina de estados se mantienen privados. `Character` ofrece métodos para consultar o cambiar los valores necesarios.
- **Abstracción:** `State` expresa qué operaciones debe ofrecer cualquier estado sin definir cómo se comporta cada uno.
- **Polimorfismo:** la máquina almacena estados como `State*` y llama a sus métodos virtuales. Así puede actualizar `IdleState`, `WalkState` o `JumpState` mediante la misma interfaz.

La máquina cambia entre los estados cuando el jugador empieza a moverse, deja de hacerlo, salta o vuelve al suelo. Cada estado selecciona la animación correspondiente al entrar.

## Compilar y abrir el proyecto

Se necesita Godot, Python, SCons y el submódulo `godot-cpp`. Si clonas el repositorio desde cero, incluye el submódulo:

```bash
git clone --recurse-submodules https://github.com/Nazephia/EUNY.git
cd EUNY
```

Para compilar la extensión en Linux x86_64:

```bash
scons platform=linux target=template_release arch=x86_64
```

Después, abre `eto-uzhe-ne-ya-/project.godot` con Godot. La extensión busca la biblioteca compilada en `eto-uzhe-ne-ya-/bin/`, según la ruta configurada en `euny.gdextension`.


## Descarga

La beta 0.2 está disponible en [GitHub Releases](https://github.com/Nazephia/EUNY/releases/tag/beta-v0.2).
