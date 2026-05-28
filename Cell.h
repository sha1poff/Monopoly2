#pragma once
#include "pch.h"
#include "Constants.h"


class Cell {
protected:
    std::string name;
    CellType type;

public:
    Cell(std::string n, CellType t) : name(n), type(t) {}
    virtual ~Cell() = default;

    std::string GetName() const { return name; }
    CellType GetType() const { return type; }
};

class JailCell : public Cell {
public:
    JailCell() : Cell("Тюрьма / На экскурсии", CellType::Jail) {}
};

class GoToJailCell : public Cell {
public:
    GoToJailCell() : Cell("Отправляйтесь в тюрьму", CellType::GoToJail) {}
};

class FreeParkingCell : public Cell {
public:
    FreeParkingCell() : Cell("Бесплатная парковка", CellType::FreeParking) {}
};

class TaxCell : public Cell {
private:
    int taxAmount;

public:
    TaxCell(std::string n, int amount) : Cell(n, CellType::Tax), taxAmount(amount) {}

    int GetTaxAmount() const { return taxAmount; }
};