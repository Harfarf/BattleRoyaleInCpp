#include "GameManager.h"
#include "Player.h"
#include <iostream>
#include <limits>
#include <string>

GameManager::GameManager() = default;
GameManager::~GameManager() = default;

void GameManager::StartGame()
{
    ConfigurePlayer();
    // Aquí iría el resto: configurar mundo, batalla, etc.
}

// ---------------------------------------------------------------------------
// Reparto de características
// ---------------------------------------------------------------------------

void GameManager::PrintRules() const
{
    std::cout << "REPARTO DE CARACTERISTICAS" << std::endl;
    std::cout << "Cada caracteristica empieza en " << kBaseStat << "." << std::endl;
    std::cout << "Tienes " << kExtraPoints << " puntos adicionales para repartir." << std::endl;
    std::cout << "Maximo por caracteristica: " << kMaxStat << "." << std::endl;
    std::cout << "Caracteristicas: strength, mana, speed, defense." << std::endl;
    std::cout << "La vida se calcula automaticamente: 80 + defense * 4 + strength * 2." << std::endl;
}

int GameManager::ComputeHealth(int strength, int defense) const
{
    return 80 + defense * 4 + strength * 2;
}

void GameManager::PrintStatsPreview(int str, int man, int spd, int def) const
{
    std::cout << "Resumen actual" << std::endl;
    std::cout << "Strength: " << str << std::endl;
    std::cout << "Mana:     " << man << std::endl;
    std::cout << "Speed:    " << spd << std::endl;
    std::cout << "Defense:  " << def << std::endl;
    std::cout << "Health:   " << ComputeHealth(str, def) << " (derivada)" << std::endl;
}

bool GameManager::ReadInt(int& out) const
{
    if (!(std::cin >> out))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    return true;
}

int GameManager::AskPointsForStat(const char* statName, int currentValue, int remainingPoints) const
{
    const int maxAddable = kMaxStat - currentValue;
    if (maxAddable <= 0)
    {
        std::cout << statName << " ya esta al maximo (" << kMaxStat << ")." << std::endl;
        return 0;
    }

    const int cap = std::min(maxAddable, remainingPoints);

    while (true)
    {
        std::cout << "Puntos para " << statName
            << " (actual " << currentValue
            << ", puedes anadir 0.." << cap
            << ", te quedan " << remainingPoints << "): ";

        int input = 0;
        if (!ReadInt(input))
        {
            std::cout << "Entrada no valida. Introduce un numero entero." << std::endl;
            continue;
        }

        if (input < 0 || input > cap)
        {
            std::cout << "Cantidad fuera de rango. Debe estar entre 0 y " << cap << "." << std::endl;
            continue;
        }
        return input;
    }
}

void GameManager::ConfigurePlayer()
{
    PrintRules();

    int strength = kBaseStat;
    int mana = kBaseStat;
    int speed = kBaseStat;
    int defense = kBaseStat;

    int remaining = kExtraPoints;

    // Reparto stat por stat. Si el jugador pone menos del maximo,
    // el resto queda para las siguientes stats.
    // Al final, si sobran puntos, se le avisa y se le deja repartirlos
    // en una pasada extra hasta agotarlos.

    auto allocate = [&](int& stat, const char* name)
        {
            if (remaining <= 0) return;
            int add = AskPointsForStat(name, stat, remaining);
            stat += add;
            remaining -= add;
        };

    allocate(strength, "strength");
    allocate(mana, "mana");
    allocate(speed, "speed");
    allocate(defense, "defense");

    // Si sobran puntos (el jugador no llego al maximo en ninguna),
    // hacemos pasadas extra hasta agotarlos o hasta que no quiera meter mas.
    while (remaining > 0)
    {
        PrintStatsPreview(strength, mana, speed, defense);
        std::cout << "Te quedan " << remaining << " puntos sin repartir." << std::endl;
        std::cout << "Quieres repartirlos? (1 = si, 0 = terminar igualmente): ";

        int choice = 0;
        if (!ReadInt(choice)) { std::cout << "Entrada no valida." << std::endl; continue; }
        if (choice == 0) break;

        // Repartir en la stat que elija el usuario
        std::cout << "Elige stat (0=str, 1=mana, 2=speed, 3=defense): ";
        int which = 0;
        if (!ReadInt(which) || which < 0 || which > 3)
        {
            std::cout << "Opcion no valida." << std::endl;
            continue;
        }

        int* target = nullptr;
        const char* targetName = "";
        switch (which)
        {
        case 0: target = &strength; targetName = "strength"; break;
        case 1: target = &mana;     targetName = "mana";     break;
        case 2: target = &speed;    targetName = "speed";    break;
        case 3: target = &defense;  targetName = "defense";  break;
        }

        int add = AskPointsForStat(targetName, *target, remaining);
        *target += add;
        remaining -= add;
    }

    const int health = ComputeHealth(strength, defense);

    PrintStatsPreview(strength, mana, speed, defense);

    // Crear el Player. weapon = nullptr de momento; se asignara despues.
    player = std::make_unique<Player>(
        static_cast<float>(strength),
        static_cast<float>(mana),
        health,
        static_cast<float>(speed),
        static_cast<float>(defense),
        nullptr
    );

    std::cout << "Jugador creado correctamente." << std::endl;
}