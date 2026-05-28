#pragma once
#include "Player.h"
#include "Property.h"
#include "pch.h"

class ComputerPlayer : public Player {
public:
    ComputerPlayer(int id, std::string name) : Player(id, name + " (ИИ)") {}

    bool DecidePurchase(Property* property) override {
        if (balance >= property->GetPrice() + 200) {
            std::cout << "[Бот]: " << playerName << " решает КУПИТЬ " << property->GetName() << ".\n";
            return true;
        }
        std::cout << "[Бот]: " << playerName << " отказывается от покупки.\n";
        return false;
    }

    int DecideJailAction() override {
        if (turnsInJail < 2) {
            std::cout << "[Бот]: " << playerName << " решает бросать кубики.\n";
            return 2;
        }
        std::cout << "[Бот]: " << playerName << " платит штраф 50$.\n";
        return 1;
    }

    void WaitTurn() override {
        std::cout << "[Бот]: " << playerName << " анализирует ход...\n";
    }
};