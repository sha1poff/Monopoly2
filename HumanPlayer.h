#pragma once
#include "Player.h"
#include "Property.h"
#include "pch.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(int id, std::string name) : Player(id, name) {}

    bool DecidePurchase(Property* property) override {
        int choice = 0;
        std::cout << "Хотите купить за " << property->GetPrice() << " $? (1 - Да, 0 - Нет): ";
        std::cin >> choice;
        return choice == 1;
    }

    int DecideJailAction() override {
        int choice = 0;
        std::cout << "1. Заплатить штраф 50$\n2. Попытаться выкинуть дубль\nВыбор: ";
        std::cin >> choice;
        return choice;
    }

    void WaitTurn() override {
        std::cout << "\nНажмите Enter, чтобы бросить кубики...";
        std::cin.ignore(10000, '\n');
        std::cin.get();
    }
};