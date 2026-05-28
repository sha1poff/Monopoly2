#include "pch.h"
#include "GameManager.h"
#include "Property.h"
#include "Card.h"


GameManager::GameManager() : currentPlayerIndex(0), isGameOver(false) {
    // Инициализация генератора случайных чисел для бросков кубиков
    srand(static_cast<unsigned int>(time(0)));
}

void GameManager::StartGame() {
    std::cout << "Игра начинается" << std::endl;
    GameLoop();
}

void GameManager::GameLoop() {
    while (!isGameOver) {
        Player* currentPlayer = playersList[currentPlayerIndex].get();

        // Пропускаем ход, если игрок уже банкрот
        if (currentPlayer->GetBalance() < 0) {
            NextTurn();
            continue;
        }

        // Разделение логики в зависимости от состояния игрока
        if (currentPlayer->IsInJail()) {
            HandleJailTurn(currentPlayer);
        }
        else {
            NormalTurn(currentPlayer);
        }

        CheckWinCondition();
        NextTurn();
    }
}

void GameManager::NormalTurn(Player* player) {
    PrintPlayerStatus(player);
    player->WaitTurn(); // У человека вызовет паузу, ИИ пропустит её

    int diceRoll = RollDice();
    std::cout << "[Кубики]: Выпало число " << diceRoll << "\n";

    player->Move(diceRoll);
    ProcessCell(player, diceRoll);
}

void GameManager::HandleJailTurn(Player* player) {
    PrintPlayerStatus(player);
    std::cout << "[Тюрьма]: Находится под стражей (Ход " << player->GetTurnsInJail() + 1 << " из 3).\n";

    // Запрос решения у стратегии игрока (Человек выбирает через cin, ИИ решает по алгоритму)
    int choice = player->DecideJailAction();

    if (choice == 1) {
        std::cout << "[Интерфейс]: Игрок " << player->GetName() << " уплатил штраф 50$ и вышел на свободу.\n";
        player->ChangeBalance(-50);
        player->ReleaseFromJail();
        NormalTurn(player); // После уплаты штрафа игрок ходит в тот же ход
    }
    else if (choice == 2) {
        int d1 = (rand() % 6) + 1;
        int d2 = (rand() % 6) + 1;
        std::cout << "[Кубики]: Попытка дубля: [" << d1 << "] и [" << d2 << "]\n";

        if (d1 == d2) {
            std::cout << "[Интерфейс]: Отличные новости! Выпал дубль. Вы свободны!\n";
            player->ReleaseFromJail();
            player->Move(d1 + d2);
            ProcessCell(player, d1 + d2);
        }
        else {
            std::cout << "[Интерфейс]: Дубль не выпал. Вы остаетесь в тюрьме.\n";
            player->IncrementJailTurn();

            // Если это был 3-й неудачный ход, игрок платит штраф принудительно
            if (player->GetTurnsInJail() >= 3) {
                std::cout << "[Интерфейс]: Срок заключения истек. Автоматическое списание 50$.\n";
                player->ChangeBalance(-50);
                player->ReleaseFromJail();
            }
        }
    }
}

void GameManager::ProcessCell(Player* player, int diceRoll) {
    Cell* cell = gameBoard.GetCell(player->GetPosition());

    switch (cell->GetType()) {

    case CellType::Start: {
        std::cout << "[СТАРТ]: Вы отдыхаете на клетке СТАРТ. Наберитесь сил перед новым кругом.\n";
        break;
    }

    case CellType::Property: {
        Property* property = static_cast<Property*>(cell);

        // Предполагаем, что метод называется GetOwnerId(). 
        // Если это просто публичная переменная, замени на property->ownerId
        int ownerId = property->GetOwnerId();

        if (ownerId == -1) {
            // Поле ничье (ID равен -1) — предлагаем купить
            OfferPurchase(player, property);
        }
        else if (ownerId == player->GetId()) {
            // Поле принадлежит текущему игроку (ID совпали)
            std::cout << "[Недвижимость]: Это ваша собственность. Никаких плат не требуется.\n";
        }
        else {
            // Поле принадлежит оппоненту. Ищем владельца в списке игроков по ID
            Player* owner = nullptr;
            for (const auto& p : playersList) {
                if (p->GetId() == ownerId) {
                    owner = p.get();
                    break;
                }
            }

            if (owner != nullptr) {
                int rent = property->CalculateRent(diceRoll); // Передаем кубики для расчета аренды
                std::cout << "[Аренда]: Поле принадлежит игроку " << owner->GetName()
                    << ". Вы должны заплатить ренту: " << rent << " $\n";

                player->ChangeBalance(-rent);
                owner->ChangeBalance(rent);
            }
        }
        break;
    }

    case CellType::Tax: {
        int taxAmount = 150;
        std::cout << "[Налоги]: Государственная пошлина! Вы обязаны уплатить в банк " << taxAmount << " $\n";
        player->ChangeBalance(-taxAmount);
        break;
    }

    case CellType::Chance: {
        DrawCard(player, chanceDeck, "ШАНС");
        break;
    }

    case CellType::Chest: {
        DrawCard(player, chestDeck, "ОБЩЕСТВЕННАЯ КАЗНА");
        break;
    }

    case CellType::GoToJail: {
        std::cout << "[Полиция]: Вас поймали с поличным! Отправляйтесь прямиком в тюрьму.\n";
        player->GoToJail();
        break;
    }

    case CellType::Jail: {
        std::cout << "[Тюрьма]: Вы находитесь здесь в качестве простого посетителя.\n";
        break;
    }

    case CellType::FreeParking: {
        std::cout << "[Парковка]: Бесплатная парковка. Отличный повод перевести дух.\n";
        break;
    }

    default:
        break;
    }
}

void GameManager::OfferPurchase(Player* player, Property* property) {
    if (player->DecidePurchase(property)) {
        player->ChangeBalance(-property->GetPrice());

        // Записываем ID нового владельца. 
        // Если метод называется SetOwnerId, поправь имя. Если это переменная: property->ownerId = player->GetId();
        property->SetOwnerId(player->GetId());

        std::cout << "[Успех]: " << player->GetName() << " успешно приобрел \"" << property->GetName() << "\"\n";
    }
    else {
        std::cout << "[Отказ]: " << player->GetName() << " отказался от покупки поля \"" << property->GetName() << "\"\n";
    }
}

int GameManager::RollDice() {
    return ((rand() % 6) + 1) + ((rand() % 6) + 1);
}

void GameManager::PrintPlayerStatus(const Player* player) {
    std::cout << " ХОД ИГРОКА: " << player->GetName() << "\n";
    std::cout << " ТЕКУЩИЙ БАЛАНС: " << player->GetBalance() << " $\n";
    std::cout << " ПОЗИЦИЯ НА ПОЛЕ: " << player->GetPosition() << "\n";
}

void GameManager::NextTurn() {
    currentPlayerIndex = (currentPlayerIndex + 1) % playersList.size();
}

void GameManager::DrawCard(Player* player, std::deque<Card>& deck, const std::string& deckName) {
    if (deck.empty()) return;

    // 1. Берем верхнюю карту
    Card drawnCard = deck.front();

    // 2. Сразу удаляем её из начала очереди
    deck.pop_front();

    std::cout << "\n==================================================\n";
    std::cout << "[Колода " << deckName << "]: " << player->GetName() << " вытягивает карту...\n";
    std::cout << "\"" << drawnCard.text << "\"\n";
    std::cout << "==================================================\n";

    // 3. Отправляем карту в конец (низ колоды) — теперь они идут по кругу
    deck.push_back(drawnCard);

    // 4. Активация логики карты
    switch (drawnCard.action) {
    case CardAction::GiveMoney:
        player->ChangeBalance(drawnCard.value);
        std::cout << "[Баланс]: Изменено на +" << drawnCard.value << " $\n";
        break;

    case CardAction::TakeMoney:
        player->ChangeBalance(-drawnCard.value);
        std::cout << "[Баланс]: Изменено на -" << drawnCard.value << " $\n";
        break;

    case CardAction::MoveTo:
        std::cout << "[Движение]: Телепортация игрока на клетку " << drawnCard.value << "\n";
        player->Move(drawnCard.value - player->GetPosition());
        ProcessCell(player, 0); // Обработка новой клетки, на которую приземлились
        break;

    case CardAction::GoToJail:
        std::cout << "[Тюрьма]: Игрок конвоирован в камеру.\n";
        player->GoToJail();
        break;
    }
}

void GameManager::InitDecks() {
    chanceDeck = {
        {"Продвигайтесь до клетки 'ВПЕРЕД' (Получите зарплату).", CardAction::MoveTo, 0},
        {"Отправляйтесь на Триумфальную площадь (индекс 24).", CardAction::MoveTo, 24},
        {"Отправляйтесь на улицу Полянка (индекс 11).", CardAction::MoveTo, 11},
        {"Срочно поезжайте на Курский вокзал (индекс 5).", CardAction::MoveTo, 5},
        {"Двигайтесь до Водопровода (индекс 28) для проверки систем.", CardAction::MoveTo, 28},
        {"Банк выплачивает вам дивиденды. Получите 50$.", CardAction::GiveMoney, 50},
        {"Выиграли в лотерею! Получите 150$.", CardAction::GiveMoney, 150},
        {"Освобождение из-под стражи. Банк возвращает залог 50$.", CardAction::GiveMoney, 50},
        {"Штраф за превышение скорости на Житной. Заплатите 15$.", CardAction::TakeMoney, 15},
        {"Плата за капитальный ремонт всех ваших офисов. Заплатите 150$.", CardAction::TakeMoney, 150},
        {"Штраф за парковку в неположенном месте. Заплатите 50$.", CardAction::TakeMoney, 50},
        {"Вас выбрали председателем совета директоров. Представительские расходы: 100$.", CardAction::TakeMoney, 100},
        {"Отправляйтесь прямиком в Тюрьму. Не проходите через клетку 'ВПЕРЕД'.", CardAction::GoToJail, 0},
        {"Вас отправляют на технический осмотр. Продвиньтесь до Бесплатной Парковки (индекс 20).", CardAction::MoveTo, 20},
        {"Вы выиграли конкурс кроссвордистов в газете! Получите 10$.", CardAction::GiveMoney, 10},
        {"Отправляйтесь на самую дорогую улицу — Арбат (индекс 39).", CardAction::MoveTo, 39}
    };

    chestDeck = {
        {"Продвигайтесь до клетки 'ВПЕРЕД' (Получите зарплату).", CardAction::MoveTo, 0},
        {"Банковская ошибка в вашу пользу! Получите 200$.", CardAction::GiveMoney, 200},
        {"Расходы на услуги доктора. Заплатите 50$.", CardAction::TakeMoney, 50},
        {"Доход от продажи акций составил 50$. Получите выплату.", CardAction::GiveMoney, 50},
        {"У вас день рождения! Родственники прислали вам подарок. Получите 100$.", CardAction::GiveMoney, 100},
        {"Наступил срок выплаты по вашей страховке. Получите 100$.", CardAction::GiveMoney, 100},
        {"Счета из госпиталя. Заплатите 100$.", CardAction::TakeMoney, 100},
        {"Налог на образование. Заплатите 50$.", CardAction::TakeMoney, 50},
        {"Получите гонорар за консультационные услуги: 25$.", CardAction::GiveMoney, 25},
        {"Вы заняли второе место на конкурсе красоты МГТУ СТАНКИН! Получите 10$.", CardAction::GiveMoney, 10},
        {"Вы получили богатое наследство от дальнего родственника! Получите 150$.", CardAction::GiveMoney, 150},
        {"Возврат подоходного налога. Получите 20$.", CardAction::GiveMoney, 20},
        {"Вам пришел счет за ремонт дорог общего пользования. Заплатите 40$.", CardAction::TakeMoney, 40},
        {"Отправляйтесь прямиком в Тюрьму. Не проходите через клетку 'ВПЕРЕД'.", CardAction::GoToJail, 0},
        {"Плата за интернет и коммунальные услуги. Заплатите 25$.", CardAction::TakeMoney, 25},
        {"Выгодно продали старое оборудование. Получите 100$.", CardAction::GiveMoney, 100}
    };

    // Автоматическое перемешивание деков на старте игры
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(chanceDeck.begin(), chanceDeck.end(), g);
    std::shuffle(chestDeck.begin(), chestDeck.end(), g);
}

void GameManager::CheckWinCondition() {
    int activePlayers = 0;
    std::string winnerName;

    for (const auto& p : playersList) {
        if (p->GetBalance() >= 0) {
            activePlayers++;
            winnerName = p->GetName();
        }
    }

    // Если остался только один платежеспособный игрок — игра завершается
    if (activePlayers <= 1) {
        std::cout << "     КОНЕЦ ИГРЫ! ОПРЕДЕЛЕН ПОБЕДИТЕЛЬ: " << winnerName << "\n";
        isGameOver = true;
    }
}