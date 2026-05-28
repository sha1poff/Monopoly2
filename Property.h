#pragma once
#include "Cell.h"


class Property : public Cell {
protected:
    int price;
    int ownerId;

public:
    Property(std::string n, int p) : Cell(n, CellType::Property), price(p), ownerId(-1) {}

    int GetPrice() const { return price; }
    int GetOwnerId() const { return ownerId; }
    void SetOwnerId(int id) { ownerId = id; }

    virtual int CalculateRent(int amountOwned, int diceRoll = 0) const = 0;
};

class Street : public Property {
private:
    StreetColor color;
    int baseRent;

public:
    Street(std::string n, StreetColor c, int p, int rent)
        : Property(n, p), color(c), baseRent(rent) { }

    StreetColor GetColor() const { return color; }

    int CalculateRent(int sameColorOwned, int diceRoll = 0) const override {
        return (sameColorOwned >= 2) ? (baseRent * 2) : baseRent;
    }
};

class Railroad : public Property {
public:
    Railroad(std::string n) : Property(n, 200) {}

    int CalculateRent(int stationsOwned, int diceRoll = 0) const override {
        switch (stationsOwned)
        {
        case 1: return 25;
        case 2: return 50;
        case 3: return 100;
        case 4: return 200;
        default: return 0;
        }
    }
};

class Utility : public Property {
public:
    Utility(std::string n) : Property(n, 150) {}

    int CalculateRent(int utilitiesOwned, int diceRoll) const override {
        if (utilitiesOwned == 1) return diceRoll * 4;
        if (utilitiesOwned >= 2) return diceRoll * 10;
        return 0;
    }
};