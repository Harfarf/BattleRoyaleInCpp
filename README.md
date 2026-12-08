# Battle Royale In C++

Simulador de batallas por consola, escrito en C++. El jugador reparte los puntos de su personaje, entra en un mapa con enemigos generados al azar y combate por turnos hasta vaciar el mapa o morir.

El proyecto de Visual Studio está en `BattleRoyaleDND/`. La partida arranca en `main` (`BattleRoyaleDND.cpp`), que inicializa la semilla aleatoria y llama a `GameManager::StartGame()`.

## 1. Jerarquía de herencia (personajes y herramientas)

Hay dos jerarquías que comparten la interfaz `IDrawable` (`GetASCII` y `DrawAscii`). Los datos comunes viven en la clase base. Cada clase derivada se queda con lo que solo le pertenece a ella.

### Personajes

```
IDrawable
└── Character
    ├── Player
    ├── Dwarf
    ├── Giant
    ├── Goblin
    └── Tiefling
```

`Character` guarda el estado que todo luchador necesita: nombre, vida, fuerza, maná, velocidad, defensa, arma equipada y tipo (`CharacterType`). Desde ahí se modifican las estadísticas, se comprueba el maná y se calcula el ataque básico: daño del arma más fuerza. `Attack` es virtual puro, así que no se puede instanciar un `Character` genérico; cada raza lo implementa.

Las razas enemigas fijan su `CharacterType` y su retrato ASCII. Sus valores de creación marcan un rol distinto:

| Raza | Fuerza | Maná | Vida | Velocidad | Defensa |
| --- | ---: | ---: | ---: | ---: | ---: |
| Dwarf | 12 | 5 | 130 | 0.8 | 12 |
| Giant | 20 | 3 | 200 | 0.4 | 15 |
| Goblin | 8 | 8 | 90 | 1.5 | 4 |
| Tiefling | 10 | 15 | 110 | 1.0 | 7 |

`Player` usa las mismas estadísticas, pero las elige el usuario al empezar. Su vida no se teclea: se calcula como `80 + defensa * 4 + fuerza * 2`.

### Herramientas (armas)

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

`Weapon` concentra daño, durabilidad y el ataque especial (`SpecialAttack`, virtual puro). Si la durabilidad llega a 0, el arma deja de hacer daño.

`PhysicalWeapon` añade la probabilidad de bloqueo (`CanBlockAttack`). Espada y hacha la heredan y solo definen su efecto propio:

- **Sword**: el ataque especial baja la velocidad del objetivo.
- **Axe**: el ataque especial baja la defensa del objetivo.

`MagicalWeapon` añade el coste de maná y el ataque mágico, que hiere si el objetivo todavía tiene maná. Las armas concretas gastan maná del atacante y aplican su efecto:

- **Wand**: baja la fuerza del objetivo.
- **Staff**: cura al propio atacante.

`WeaponManager` crea un arma al azar, lanza el ataque especial o el mágico y desgasta la durabilidad.

## 2. Clase partida

`GameManager` es la partida. Controla la configuración, el mapa de enemigos, el paso de los días y el resultado.

`StartGame` sigue este orden:

1. Pinta el título y llama a `ConfigureGame`: número de enemigos (1–99) y, si el jugador quiere, la probabilidad de eventos aleatorios.
2. `ConfigurePlayer` reparte 16 puntos extra sobre una base de 1, con un máximo de 10 por estadística, pide el nombre y crea al jugador con un arma aleatoria.
3. `ConfigureWorld` llena `enemyPool` con tantos enemigos como se hayan pedido. Cada uno sale de `CharacterManager::GetRandomEnemy` (enano, gigante, goblin o tiefling) con nombre aleatorio y arma aleatoria.
4. El bucle de días (`NextDay`) se repite hasta que el jugador muere o el mapa se queda vacío.

Un día hace lo siguiente:

- `OnSunrise` avanza el día y, si está activo, lanza un evento de clima.
- `StartBattle` saca de 1 a 3 enemigos del mapa, los junta con el jugador y simula la pelea por turnos.
- Cada turno ordena a los vivos por velocidad y les da una acción. El jugador elige en el menú de combate. Cada enemigo ataca a un objetivo vivo al azar, que puede ser otro enemigo.
- Quien llega a 0 de vida sale de la batalla y, si es un enemigo, se destruye.
- Al terminar, `EndBattle` ofrece el arma del suelo (cambiarla o gastar 1 de durabilidad de la actual) y una decisión: esconderse y curar 10 de vida, o seguir luchando y ganar 3 de fuerza.
- `OnDayFinished` mata al azar entre 1 y 10 enemigos que siguen en el mapa. El mensaje nombra a cada uno.

`EndGame` distingue victoria (mapa vacío) y derrota (jugador muerto) e indica cuántos enemigos quedaban.

## 3. Menú e información al usuario

La interacción pasa por `UI`. `ShowMenu` numera las opciones y solo acepta un índice válido. `AskInt`, `AskBool` y `AskString` repiten la pregunta hasta que la respuesta entra en el rango.

Antes de repartir puntos, `PrintRules` explica la base, los puntos extra, el máximo por estadística y la fórmula de la vida. Durante el reparto se muestra el valor actual, cuántos puntos se pueden añadir y cuántos quedan.

En combate el menú es:

1. **Attack**: elige un enemigo vivo y lo golpea.
2. **Special Attack**: usa el efecto del arma. Si no hay maná suficiente, el turno no se consume.
3. **Check Your Stats**: vida, fuerza, maná, defensa y arma, en cian.
4. **Check Battle Stats**: vida y estadísticas de cada vivo, más el orden de ataque, en el amarillo de los enemigos.

El resto de decisiones de la partida (número de enemigos, eventos, nombre, cambiar de arma, curarse o seguir) usan las mismas preguntas, con el rango escrito en el propio mensaje.

## 4. Variables y métodos de clase (recuento por tipo)

Este punto no está implementado.

`GameManager`, `UI`, `CharacterManager` y `WeaponManager` sí tienen un método de clase `getInstance()` y una variable de clase `instance`, porque son singletons. Eso no cuenta cuántos personajes de un mismo tipo hay en el mapa.

No hay un contador estático en `Character` ni en `Dwarf`, `Giant`, `Goblin`, `Tiefling` o `Player` que suba en el constructor y baje en el destructor. El mapa solo guarda los punteros en `enemyPool`.

## 5. Complicaciones

### a. Clases nuevas en la jerarquía

La base no se queda en un personaje y un arma. Encima de `Character` están cinco razas. Encima de `Weapon` hay una rama física (espada y hacha, con bloqueo) y una rama mágica (varita y bastón, con maná). Cada arma concreta redefine `SpecialAttack` y `GetASCII`.

### b. Algoritmos que dan realismo

- El orden de turno se recalcula cada ronda según la velocidad. Un goblin rápido actúa antes que un gigante lento, y la espada puede alterar ese orden al bajar la velocidad.
- El daño del golpe es la suma del daño del arma y la fuerza. Un arma rota aporta 0.
- Las armas físicas pueden bloquear el golpe según su probabilidad (espada 25 %, hacha 10 %).
- Los especiales mágicos comprueban el maná antes de aplicarse. Sin maná, el ataque no ocurre.
- Al amanecer puede nevar (fuerza −3), llover (defensa −3) o hacer viento (maná −3). El efecto se aplica al jugador y a todos los enemigos que quedan en el mapa. Ninguna estadística baja de 0.
- Entre un día y otro, parte de los enemigos que no han luchado mueren. El tamaño del grupo depende de cuántos queden.
- Tras cada batalla el jugador decide si arriesga otra pelea, más fuerte, o si se retira a curarse.
- Los enemigos no solo atacan al jugador: eligen cualquier combatiente vivo, así que pueden herirse entre ellos.

### c. Interfaz

La consola usa arte ASCII para el título, la victoria, la derrota, el clima, cada raza y cada arma. El color separa la información:

| Color | Uso |
| --- | --- |
| Cian | Jugador y sus estadísticas |
| Amarillo | Enemigos y estado de la batalla |
| Azul | Armas |
| Magenta | Eventos de clima |
| Verde | Ataque bloqueado y victoria |
| Rojo | Muertes y derrota |
| Naranja | Falta de maná |

Hay una pausa corta entre turnos y entre acciones para que el combate se pueda leer.

## 6. Estilo del código

Los atributos de `Character` son privados. Las razas solo tocan `characterType`, que es protegido, para fijar su tipo al construirse. `Attack` y `SpecialAttack` son virtuales puros, y las bases tienen destructor virtual.

La entrada del usuario está centralizada en `UI`, y la creación aleatoria de enemigos y armas en `CharacterManager` y `WeaponManager`. Varias clases documentan el contrato en el propio código: la fórmula de vida, el rango de la probabilidad de bloqueo y qué devuelve el reparto de puntos.

La privacidad no es uniforme. `Weapon::durability` es público, y `UI` declara `friend` a `GameManager` y `WeaponManager` para que usen métodos que están en la parte privada. Los comentarios cubren la configuración del jugador y algunas armas, y no el flujo de `StartBattle`.

<br>

## Autores

- Jose Luis Fernandez
- Luis Javier Moreno
- Lucía Fernández

Asignatura: Programación Avanzada C++.

Diagrama UML: [UMLD&D.drawio](https://app.diagrams.net/#HHarfarf/BattleRoyaleInCpp/battleRoyale_Lucia/UMLD%26D.drawio)

---

Tecnologías usadas:

<img src="https://cdn.jsdelivr.net/gh/devicons/devicon/icons/cplusplus/cplusplus-original.svg" alt="C++" width="36"/> <img src="https://cdn.jsdelivr.net/gh/devicons/devicon/icons/visualstudio/visualstudio-plain.svg" alt="Visual Studio Community" width="36"/>
