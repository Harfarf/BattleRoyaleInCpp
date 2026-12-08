# README

## Battle Royale en C++

**Battle Royale en C++** es un simulador de batallas por consola escrito en C++. El jugador reparte los puntos de su personaje, entra en un mapa con enemigos generados al azar y combate por turnos hasta vaciar el mapa o morir.

---

## Descripción general

El proyecto es un juego de rol por turnos en consola. El jugador:

1. Configura su personaje repartiendo puntos entre fuerza, maná, velocidad y defensa.
2. Recibe un nombre y un arma aleatoria.
3. Entra en un mapa con enemigos generados al azar (enanos, gigantes, goblins y tieflings).
4. Combate por turnos contra grupos de enemigos hasta vaciar el mapa o morir.
5. Entre batalla y batalla decide si arriesgarse a seguir luchando o retirarse a curarse.

La partida termina con victoria (mapa vacío) o derrota (jugador muerto).

---

## Estructura del proyecto
BattleRoyaleDND/ ← Proyecto de Visual Studio
└── BattleRoyaleDND.cpp ← Punto de entrada (main)
  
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

Asignatura: **Programación Avanzada C++**.

Diagrama UML: [UMLD&D.drawio](https://app.diagrams.net/#HHarfarf/BattleRoyaleInCpp/battleRoyale_Lucia/UMLD%26D.drawio)