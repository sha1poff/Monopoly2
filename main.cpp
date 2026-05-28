#include "pch.h"
#include "windows.h"
#include "GameManager.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"

int main() {
    // Настройка локализации для корректного вывода кириллицы в консоли Windowsы
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    GameManager manager;
    int playerCount = 0;

    // 1. Запрос количества игроков с валидацией ввода
    while (playerCount < 2 || playerCount > 8) {
        std::cout << "Введите количество игроков (от 2 до 8): ";
        if (!(std::cin >> playerCount)) {
            std::cin.clear(); // Сброс флага ошибки ввода
            std::cin.ignore(10000, '\n'); // Очистка буфера
            std::cout << "Введено некорректное значение. Требуется число.\n";
            continue;
        }
        if (playerCount < 2 || playerCount > 8) {
            std::cout << "По правилам Монополии нужно от 2 до 8 участников.\n";
        }
    }

    // 2. Поочередная настройка каждого участника
    for (int i = 0; i < playerCount; ++i) {
        std::string name;
        int typeChoice = 0;

        // Очищаем буфер от предыдущего символа новой строки '\n', чтобы getline работал корректно
        std::cin.ignore(10000, '\n');

        std::cout << "Введите имя игрока: ";
        std::getline(std::cin, name);

        // Автоматическое имя, если пользователь нажал Enter без ввода
        if (name.empty()) {
            name = "Игрок_" + std::to_string(i + 1);
        }

        // Выбор типа управления для данного игрока
        while (typeChoice != 1 && typeChoice != 2) {
            std::cout << "Тип игрока? (1 - Человек, 2 - Компьютерный бот): ";
            if (!(std::cin >> typeChoice)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Требуется ввести цифру 1 или 2.\n";
                continue;
            }
            if (typeChoice != 1 && typeChoice != 2) {
                std::cout << "Неверный выбор. Попробуйте еще раз.\n";
            }
        }

        // 3. Динамическое создание объектов через Фабрику/make_unique
        if (typeChoice == 1) {
            manager.playersList.push_back(std::make_unique<HumanPlayer>(i, name));
            std::cout << "Живой игрок \"" << name << "\" (ID: " << i << ") добавлен в сессию.\n";
        }
        else {
            manager.playersList.push_back(std::make_unique<ComputerPlayer>(i, name));
            std::cout << "Компьютерный ИИ \"" << name << "\" (ID: " << i << ") добавлен в сессию.\n";
        }
    }

    manager.StartGame();

    return 0;
}