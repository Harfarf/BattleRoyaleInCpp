# README

## Battle Royale en C++

**Battle Royale en C++** es un simulador de batallas por consola escrito en C++. El jugador reparte los puntos de su personaje, entra en un mapa con enemigos generados al azar y combate por turnos hasta vaciar el mapa o morir.

---

## Descripción general

El proyecto es un juego de rol por turnos en consola. El jugador:

1. Configura su personaje repartiendo puntos entre fuerza, maná, velocidad y defensa.
2. Recibe un nombre y un arma aleatoria.
3. Entra en un mapa con enemigos generados al azar (Dwarf, Giant, Goblin y Tiefling).
4. Combate por turnos contra grupos de enemigos hasta vaciar el mapa o morir.
5. Entre batalla y batalla decide si arriesgarse a seguir luchando o retirarse a curarse.

La partida termina con victoria (mapa vacío) o derrota (jugador muerto).

---

## Enemigos

Cada enemigo sale al azar, con nombre propio y un arma. Estas son sus estadísticas de partida:

| Tipo | Fuerza | Maná | Vida | Velocidad | Defensa |
| --- | ---: | ---: | ---: | ---: | ---: |
| Dwarf | 12 | 5 | 130 | 0.8 | 12 |
| Giant | 20 | 3 | 200 | 0.4 | 15 |
| Goblin | 8 | 8 | 90 | 1.5 | 4 |
| Tiefling | 10 | 15 | 110 | 1.0 | 7 |

El Giant pega fuerte y aguanta mucho, pero es el más lento. El Goblin es el más rápido y el más frágil. El Dwarf se defiende bien. El Tiefling es el que más maná tiene.

---

## Armas y ataques

El golpe normal suma el daño del arma y la fuerza del personaje. Sword y Axe pueden bloquear un golpe que les llegue. Wand y Staff gastan 1 de maná al usar el especial; si no hay maná, el ataque no se hace.

| Arma | Daño | Bloqueo | Ataque especial |
| --- | ---: | --- | --- |
| Sword | 15 | 25 % | Baja 0.2 la velocidad del objetivo |
| Axe | 22 | 10 % | Baja 3 la defensa del objetivo |
| Wand | 12 | No | Baja 3 la fuerza del objetivo |
| Staff | 16 | No | Cura 20 de vida a quien lo usa |

Todas empiezan con 5 de durabilidad. Si llega a 0, el arma se rompe.

---

## Estructura del proyecto

```
BattleRoyaleDND/            ← Proyecto de Visual Studio
└── BattleRoyaleDND.cpp     ← Punto de entrada (main)
```

El `main` inicializa la semilla aleatoria y llama a `GameManager::StartGame()`, que arranca la partida.

---

## Cómo ejecutar

1. Abre el proyecto `BattleRoyaleDND/` en **Visual Studio Community**.
2. Compila y ejecuta.
3. Sigue las instrucciones en consola: configuración de enemigos, reparto de puntos, nombre y combate.

No se requieren dependencias externas más allá de un compilador de C++ y Visual Studio.

---

## Tecnologías

<img src="https://cdn.jsdelivr.net/gh/devicons/devicon/icons/cplusplus/cplusplus-original.svg" alt="C++" width="36"/> <img src="https://cdn.jsdelivr.net/gh/devicons/devicon/icons/visualstudio/visualstudio-plain.svg" alt="Visual Studio Community" width="36"/>

- **C++**
- **Visual Studio Community**

---

## Autores

- Jose Luis Fernández Moreno
- Luis Javier Moreno Rojas
- Lucía Fernández Tamargo

---

<img src="https://cdn.simpleicons.org/diagramsdotnet/F08705" alt="draw.io" width="36"/>

Diagrama UML: [UMLD&D.drawio](https://app.diagrams.net/#HHarfarf/BattleRoyaleInCpp/main/UMLD%26D.drawio)

<img src="https://cdn.jsdelivr.net/gh/devicons/devicon/icons/confluence/confluence-original.svg" alt="Confluence" width="36"/>

Confluence: [Battle Royale](https://joseluisfernandezm1.atlassian.net/wiki/spaces/BattleRoya/overview)
