#pragma once
#include <memory>

class Player;

class GameManager
{
public:
    GameManager();
    ~GameManager();
    void StartGame();

private:
    // Constantes del reparto (Opción B)
    static constexpr int kBaseStat = 1;
    static constexpr int kExtraPoints = 16;
    static constexpr int kMaxStat = 10;

    std::unique_ptr<Player> player;

    void ConfigurePlayer();
    void PrintRules() const;
    void PrintStatsPreview(int str, int man, int spd, int def) const;
    int  ComputeHealth(int strength, int defense) const;

    // Pide al usuario cuántos puntos meter en una stat concreta.
    // Devuelve los puntos asignados (0 si el usuario decide no meter).
    int  AskPointsForStat(const char* statName, int currentValue, int remainingPoints) const;

    // Lee un entero por consola con validación. Devuelve false si la entrada no es válida.
    bool ReadInt(int& out) const;
};