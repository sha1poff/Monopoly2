#pragma once
#include "pch.h"

class Property;

class Player {
protected:
    int playerId;
    std::string playerName;
    int balance;
    int currentPosition;
    bool isInJail;
    int turnsInJail;

public:
    Player(int id, std::string name);
    virtual ~Player() = default;

    void Move(int steps);
    void ChangeBalance(int amount);
    void GoToJail();
    void ReleaseFromJail();
    void IncrementJailTurn();

    int GetId() const;
    int GetPosition() const;
    int GetBalance() const;
    std::string GetName() const;
    bool IsInJail() const;
    int GetTurnsInJail() const;

    // Виртуальные методы для стратегий поведения
    virtual bool DecidePurchase(Property* property) = 0;
    virtual int DecideJailAction() = 0;
    virtual void WaitTurn() = 0;
};