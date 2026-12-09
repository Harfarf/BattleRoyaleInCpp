# Documentación técnica — Battle Royale DND

Simulador de combate por consola. Un jugador reparte estadísticas, entra en un mapa de enemigos generados al azar y pelea por turnos a lo largo de varios días hasta vaciar el mapa o morir.

El proyecto de Visual Studio está en `BattleRoyaleDND/`. El estándar de compilación es C++20.

## Arranque

`main` (`BattleRoyaleDND.cpp`) hace dos cosas: siembra `srand` con `time(nullptr)` y llama a `GameManager::getInstance()->StartGame()`.

No hay bucle de juego en `main`. Toda la partida vive dentro de `GameManager`.

## Sistemas

Hay cuatro sistemas. `GameManager`, `UI`, `CharacterManager` y `WeaponManager` se crean una sola vez: el constructor es privado y se entra por `getInstance()`. Los personajes y las armas se pasan como punteros.

| Sistema | Clase | Responsabilidad |
| --- | --- | --- |
| Partida | `GameManager` | Configuración, mapa, días, batallas, victoria y derrota |
| Presentación y entrada | `UI` | Texto, menús, validación de consola, ASCII y reparto de puntos |
| Personajes | `CharacterManager` | Crear enemigos, aplicar daño, resolver el nombre que se muestra |
| Armas | `WeaponManager` | Crear armas, daño, durabilidad y ataques especiales |

`GameManager` es `friend` de `UI`, así que puede llamar a métodos privados de la interfaz (menús, reglas, reparto de puntos). `UI` es `friend` de `GameManager`, así que `PrintStatsPreview` puede llamar a `ComputeHealth`, que es privado. `WeaponManager` es `friend` de `Weapon` y es el único que puede bajar la durabilidad.

```
main
 └── GameManager::StartGame
      ├── UI            (preguntas, mensajes, ASCII)
      ├── CharacterManager   (enemigos y daño)
      └── WeaponManager      (arma inicial, botín, especiales)
```

## Ciclo de partida

`StartGame` sigue este orden:

1. `UI::DrawGameStartASCII`
2. `ConfigureGame`: número de enemigos (1–99) y, si el jugador quiere, probabilidad de eventos (1–100).
3. `ConfigurePlayer`: reparto de puntos y creación del `Player`.
4. `ConfigureWorld`: llena `enemyPool` (`std::list<Character*>`) con `CharacterManager::GetRandomEnemy`.
5. Bucle `while (!endGame) NextDay()`.
6. `EndGame` y `delete player`.

### Un día (`NextDay`)

1. `OnSunrise` suma un día. Si los eventos están activos y `rand() % 100` cae por debajo de la probabilidad, llama a `ConfigureRandomEvent`.
2. Bucle de batallas: `StartBattle` y, si la partida no ha terminado, `EndBattle`. Se repite mientras el jugador elija seguir luchando y queden enemigos en el mapa.
3. Si el mapa se queda vacío, victoria y se sale.
4. `OnDayFinished`: muertes nocturnas y mensaje de cierre del día.

### Evento de clima (`ConfigureRandomEvent`)

`RandomEvents` vale `rand() % 3`. El efecto se aplica al jugador y a cada enemigo que sigue en `enemyPool`. Las estadísticas no bajan de 0.

| Valor | Texto | Efecto |
| --- | --- | --- |
| `ReduceAttack` | nieve | fuerza −3 |
| `ReduceDefense` | lluvia | defensa −3 |
| `ReduceMana` | viento | maná −3 |

### Batalla (`StartBattle`)

Si `enemyPool` está vacío, la partida se marca como ganada y la función vuelve.

Si no:

1. Entran en la batalla de 1 a 3 enemigos (`(rand() % 3) + 1`, recortado al tamaño del mapa).
2. `splice` mueve esos characters desde `enemyPool` a una `list<Character*>` local. El personaje no se copia y deja de estar en el mapa.
3. El jugador se añade al final de esa lista.
4. Mientras haya más de un contendiente:
   - A partir del segundo turno hay una pausa de `turnPauseMs` (1800 ms) y el texto "Turn finished".
   - La lista se ordena por `GetSpeed()` de mayor a menor.
   - Cada character vivo actúa. El jugador elige en el menú. Un enemigo elige un objetivo vivo al azar, que puede ser otro enemigo.
   - Entre acciones hay una pausa de `actionPauseMs` (1200 ms).
   - Al cerrar la ronda, `remove_if` saca a quien tenga vida 0. Los enemigos muertos se hacen `delete`. El jugador no.
5. Si el jugador muere, `enemiesRemaining = CountEnemiesAlive(...)`, se pinta el mensaje de muerte y se vuelve. `EndGame` usa ese número.
6. Si el mapa queda vacío al salir, victoria.

El bucle solo termina con un contendiente. Si el jugador sigue vivo, los enemigos de esa batalla han muerto. No vuelven a `enemyPool`.

Menú de combate (`BattleAction`):

| Opción | Efecto |
| --- | --- |
| `Attack` | Elige un enemigo vivo y llama a `Player::Attack` |
| `SpecialAttack` | `WeaponManager::TriggerSpecialAttack`. Sin maná suficiente el turno no se consume. El arma tipo Staff se lanza sobre el propio jugador ya que restaura vida, los demás se lanzan al enemigo escogido |
| `CheckPlayerStats` | `UI::DisplayCharacterStats` |
| `CheckBattleStats` | `UI::DisplayBattleStatus`: `[YOU]` o `[ENEMY]`, nombre, vida, fuerza, velocidad, defensa, maná y orden de ataque |

### Después de la batalla (`EndBattle`)

`GetRandomWeapon` crea un botín. El jugador puede equiparlo (el arma anterior se destruye) o quedarse la suya, que pierde 1 de durabilidad. Si la durabilidad llega a 0, `ReduceWeaponDurability` destruye el arma y muestra el mensaje "Your weapon has broken!".

Luego elige: esconderse y curar 10 de vida (`return true`, se acaba el día) o seguir y ganar 3 de fuerza (`return false`, otra batalla).

### Cierre del día (`OnDayFinished`)

Mata de 1 a 10 enemigos del frente de `enemyPool` (recortado al tamaño real). Cada uno se nombra, se saca de la lista y se destruye. Después se imprime cuántos siguen vivos con `CountEnemiesAlive` sobre una lista de batalla vacía, así que el número es `enemyPool.size()`. Si el mapa queda vacío, victoria.

`CountEnemiesAlive` cuenta los enemigos que siguen vivos. Parte del tamaño de `enemyPool` y suma los de la lista que recibe, menos el jugador y los que ya tienen 0 de vida. Si el jugador muere, esa lista es la batalla en curso, así que también entran los enemigos que siguen en la pelea. Al acabar el día la lista llega vacía, y el resultado es solo lo que queda en el mapa.

## Interfaz

`IDrawable` es la única interfaz. La implementan `Character` y `Weapon`.

| Método | Contrato |
| --- | --- |
| `GetASCII() const` | Devuelve el dibujo. Tiene implementación por defecto |
| `DrawAscii()` | Puro. Cada clase decide el color y escribe por `UI::ShowMessage` |
| destructor virtual | Las clases se borran por puntero |

Colores de consola (ANSI):

| Código | Dónde |
| --- | --- |
| 36 cian | Jugador y sus estadísticas |
| 33 amarillo | Enemigos, estado de la batalla |
| 34 azul | Armas |
| 35 magenta | Eventos de clima |
| 32 verde | Ataque bloqueado y victoria |
| 31 rojo | Muertes, derrota, arma rota |
| 38;5;208 naranja | Falta de maná |

## Herencia de personajes

```
IDrawable
└── Character
    ├── Player
    ├── Dwarf
    ├── Giant
    ├── Goblin
    └── Tiefling
```

`Character` no se puede instanciar: `Attack` es virtual puro. Las cinco clases derivadas implementan `Attack` llamando a `Character::Attack`. Ese golpe suma el daño del arma y la fuerza, y resta el resultado a la vida del objetivo con `CharacterManager::ModifyCharacterHealth`.

`characterType` es `protected`. Cada raza lo asigna en el cuerpo del constructor. El resto de atributos es privado.

`ModifyHealth` es el único sitio donde el bloqueo entra en el daño. Si la cantidad es negativa y el arma es una `PhysicalWeapon` (`dynamic_cast`) y `CanBlockAttack()` devuelve true, la vida no cambia y la función devuelve false. `CharacterManager::ModifyCharacterHealth` traduce ese false en el mensaje verde de ataque bloqueado.

`HasEnoughMana` trata el coste como valor absoluto: un coste guardado en negativo también vale.

Datos con los que `GetRandomEnemy` construye cada raza. El arma y el nombre se generan en esa misma llamada.

| Clase | Fuerza | Maná | Vida | Velocidad | Defensa |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Dwarf` | 12 | 5 | 130 | 0.8 | 12 |
| `Giant` | 20 | 3 | 200 | 0.4 | 15 |
| `Goblin` | 8 | 8 | 90 | 1.5 | 4 |
| `Tiefling` | 10 | 15 | 110 | 1.0 | 7 |

El jugador no usa esa tabla. Sale de `ConfigurePlayer`: cada estadística empieza en `UI::kBaseStat` (1), hay `kExtraPoints` (16) puntos y el máximo por estadística es `kMaxStat` (10). La vida es `ComputeHealth`: `80 + defensa * 4 + fuerza * 2`.

El nombre de un enemigo es `adjetivo + apellido + raza`, con dos tablas de 11 cadenas indexadas por `rand() % 11`.

### `Character`

| Método | Qué hace |
| --- | --- |
| Constructor | Inicializa fuerza, maná, vida, velocidad, defensa, arma y nombre. No toca `characterType` |
| `Attack` | Virtual puro en la cabecera. La implementación de la base aplica el golpe común. Las razas la llaman |
| `ModifyHealth(int)` | Suma vida, la recorta a 0 y puede bloquear el golpe. Devuelve false si lo bloquea |
| `ModifyStrength` / `ModifyMana` / `ModifySpeed` / `ModifyDefense` | Suman y recortan a 0 |
| `HasEnoughMana(float)` | Compara el maná con el valor absoluto del coste. Si falta, escribe el aviso naranja y devuelve false |
| `AssignWeapon` | Sustituye `currentWeapon`. No destruye el arma anterior |
| `GetHealth`, `GetMana`, `GetStrength`, `GetSpeed`, `GetDefense`, `GetName`, `GetCurrentWeapon` | Lectura |
| `GetCharacterType` | Devuelve `characterType`. |
| `DrawAscii` | ASCII en amarillo. `Player` lo pisa y lo pinta en cian |
| `GetASCII` | Dibujo por defecto. Cada raza y el jugador lo sustituyen |

### `Player`, `Dwarf`, `Giant`, `Goblin`, `Tiefling`

Cada una fija su `CharacterType`, sustituye `GetASCII` e implementa `Attack` delegando en la base. No hay diferencias de reglas entre razas más allá de las estadísticas de creación y del dibujo.

## Herencia de armas

```
IDrawable
└── Weapon
    ├── PhysicalWeapon
    │   ├── Sword
    │   └── Axe
    └── MagicalWeapon
        ├── Wand
        └── Staff
```

`SpecialAttack` es virtual puro. `WeaponManager::GetRandomWeapon` hace `rand() % 4` y construye una de las cuatro armas concretas. Todas salen con durabilidad 5.

| Arma | Daño | Bloqueo | Especial |
| --- | ---: | ---: | --- |
| `Sword` | 15 | 0.25 | Velocidad del objetivo −0.2. No gasta maná |
| `Axe` | 22 | 0.10 | Defensa del objetivo −3. No gasta maná |
| `Wand` | 12 | no | Fuerza del objetivo −3. Cuesta 1 de maná |
| `Staff` | 16 | no | Cura 20 de vida al atacante. Cuesta 1 de maná |

El coste de maná está guardado en negativo y se aplica con `ModifyMana`, que suma ese valor.

### `Weapon`

| Método | Qué hace |
| --- | --- |
| Constructor | Guarda daño y durabilidad |
| `GetDamage` | Protegido. Devuelve 0 si `durability <= 0`; si no, el daño base. Solo lo usa `WeaponManager::GetWeaponDamage` |
| `ReduceDurability` | Privado. Solo `WeaponManager`, que es `friend` |
| `GetWeaponType` | Lee `weaponType`, asignado por cada arma concreta |
| `SpecialAttack` | Virtual puro. `target` es quien recibe el efecto; `attacker` es quien lo lanza |
| `DrawAscii` | ASCII en azul |
| `durability` | Público. El resto del código lo lee directamente |

### `PhysicalWeapon`

Guarda `blockingProbability` en el rango 0–1. `CanBlockAttack` hace `(double)rand() / RAND_MAX < blockingProbability`.

`Sword` y `Axe` heredan ese comportamiento y solo definen su `SpecialAttack`.

### `MagicalWeapon`

`MagicalAttack` es un golpe aparte del especial. Si el atacante puede pagar `manaCost` (−10), paga ese coste y el objetivo recibe `healthDamage` (−25). Da igual el maná que le quede al objetivo. El combate no llama a este método. El menú usa `TriggerSpecialAttack`, que acaba en `Wand::SpecialAttack` o `Staff::SpecialAttack`.

`Wand` y `Staff` definen su propio `manaCost`, que hace override al de la base dentro de sus métodos.

## `GameManager`

Estado relevante:

| Campo | Uso |
| --- | --- |
| `player` | El único `Player*` |
| `playerName` | Texto pedido al crear al personaje. Reemplaza el nombre `"Player"` con el que se construye |
| `enemyPool` | Enemigos que todavía no están dentro de una batalla |
| `numberOfEnemies` | Tamaño inicial del mapa |
| `wantRandomEvents`, `probabilityOfRandomEvents` | Clima al amanecer |
| `day`, `turn` | Día actual y turno dentro de la batalla en curso |
| `endGame`, `win` | Fin de partida y resultado |
| `enemiesRemaining` | Enemigos restantes vivos en el mundo |
| `battleEnded` | Lo devuelve `EndBattle`: true si el jugador se esconde hasta el día siguiente |

| Método | Qué hace |
| --- | --- |
| `getInstance` | Crea el singleton la primera vez |
| `StartGame` | Flujo completo descrito arriba |
| `ConfigureGame` | Enemigos y eventos |
| `ConfigurePlayer` | Puntos, `Player` y pregunta del nombre |
| `ConfigureWorld` | Rellena `enemyPool` |
| `NextDay` | Amanecer, batallas y cierre |
| `OnSunrise` | Incrementa el día y puede lanzar el clima |
| `ConfigureRandomEvent` | Aplica nieve, lluvia o viento |
| `StartBattle` | Saca enemigos del mapa y resuelve los turnos |
| `EndBattle` | Botín, durabilidad y decisión de seguir o curarse. Devuelve true si el día termina |
| `OnDayFinished` | Muertes nocturnas y recuento de vivos |
| `EndGame` | Mensaje de victoria o derrota |
| `CountEnemiesAlive` | Mapa más enemigos vivos de la lista que recibe |
| `SelectPlayerTarget` | Menú de objetivos con vida mayor que 0. Puede devolver null |
| `ComputeHealth` | `80 + defensa * 4 + fuerza * 2` |

## `UI`

Casi todo es privado. Desde fuera, cualquier sistema puede usar `getInstance()` y `ShowMessage`. El resto lo usa `GameManager` por amistad.

| Método | Qué hace |
| --- | --- |
| `ShowMessage` | `cout` del texto recibido. No añade salto de línea |
| `ShowMenu` | Numera desde 1, valida con `AskInt` y devuelve el índice en base 0 |
| `AskInt` | Repite hasta que el entero cae en `[min, max]` |
| `AskBool` | Repite hasta `y` o `n` |
| `AskString` | Repite hasta una línea no vacía |
| `ReadInt` | Un `cin >>`. Limpia el flujo si falla. No descarta el resto de la línea |
| `AskPointsForStat` | Pregunta cuántos puntos sumar a una estadística, entre 0 y el mínimo entre lo que queda y lo que cabe bajo `kMaxStat` |
| `PrintRules` | Explica base, puntos extra, máximo y fórmula de vida |
| `PrintStatsPreview` | Resumen de las cuatro estadísticas y la vida derivada |
| `DisplayCharacterStats` | Vida, fuerza, maná, defensa y arma |
| `DisplayBattleStatus` | Estado de la batalla |
| `DrawGameStartASCII`, `DrawGameWonASCII`, `DrawGameOverASCII`, `DrawRandomEventASCII` | Pantallas fijas |

Constantes del reparto, privadas: `kBaseStat = 1`, `kExtraPoints = 16`, `kMaxStat = 10`.

## `CharacterManager`

| Método | Qué hace |
| --- | --- |
| `GetRandomEnemy` | `rand() % 4` sobre `CharacterType` (0 enano, 1 gigante, 2 goblin, 3 tiefling). El jugador es 4 y no sale de aquí |
| `GetRandomEnemyName` | Adjetivo, apellido y raza. El `default` devuelve `"Unknown"` |
| `ModifyCharacterHealth` | Llama a `Character::ModifyHealth`. Si devuelve false, escribe "Attack Blocked!" |
| `GetCharacterName` | Devuelve `GetName()` para los cinco tipos. Cualquier otro valor cae en `"Unknown"` |

## `WeaponManager`

| Método | Qué hace |
| --- | --- |
| `GetRandomWeapon` | Espada, hacha, varita o bastón |
| `GetWeaponDamage` | 0 si el puntero es null; si no, `Weapon::GetDamage` |
| `GetWeaponName` | `"Sword"`, `"Axe"`, `"Wand"`, `"Staff"` o `"Unknown"` |
| `GetWeaponActionText` | Texto del especial, para el mensaje de combate |
| `TriggerSpecialAttack` | Llama a `Weapon::SpecialAttack`. Devuelve false si falta el arma o el objetivo |
| `TriggerMagicalAttack` | Hace `dynamic_cast` a `MagicalWeapon` y llama a `MagicalAttack` |
| `ReduceWeaponDurability` | Resta durabilidad. En 0 destruye el arma, pone el puntero a null y avisa en rojo |

## Memoria

Quien crea un personaje o un arma con `new` es responsable de su `delete`.

| Objeto | Dónde se crea | Dónde se destruye |
| --- | --- | --- |
| `Player` | `ConfigurePlayer` | `StartGame`, al salir |
| Enemigo del mapa | `ConfigureWorld` | Muerte en batalla, muerte nocturna, o al terminar la partida si seguía vivo |
| Arma inicial del jugador y de cada enemigo | `GetRandomWeapon` | Al cambiar de arma o al romperse, mientras el personaje sigue vivo. Al destruir al personaje, `~Character` borra el arma que lleve |
| Botín de `EndBattle` | `GetRandomWeapon` | Se equipa, o se borra si el jugador lo rechaza |

`GameManager`, `UI`, `CharacterManager` y `WeaponManager` se crean con `new` y no se destruyen. Al terminar la partida, `DeleteEnemies` borra los que sigan en `enemyPool`. Si el jugador muere durante una batalla, también borra los enemigos que ya habían salido del mapa y seguían en esa pelea. El recuento se guarda antes de borrarlos.

## Cómo extender

Una raza nueva necesita: un valor en `CharacterType`, una clase que herede de `Character`, el `case` de `GetRandomEnemy` y el de `GetRandomEnemyName`. Si el rango aleatorio sigue siendo `% 4`, la raza nueva no saldrá. Hay que subir el módulo y cubrir el caso.

Un arma nueva necesita: un valor en `WeaponType`, una clase bajo `PhysicalWeapon` o `MagicalWeapon` con `SpecialAttack` y `GetASCII`, y un `case` en `GetRandomWeapon`, `GetWeaponName` y `GetWeaponActionText`. El bloqueo solo existe si hereda de `PhysicalWeapon`, porque `ModifyHealth` comprueba ese tipo con `dynamic_cast`.
