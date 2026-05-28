#pragma once
#include "pch.h"

enum class CardAction {
    GiveMoney,      // Получить деньги из банка
    TakeMoney,      // Отдать деньги в банк
    MoveTo,         // Переместиться на определенную клетку
    GoToJail        // Отправиться в тюрьму
};

struct Card {
    std::string text;   // Текст на карточке 
    CardAction action;  // Что делает карта
    int value;          // Числовое значение 
};