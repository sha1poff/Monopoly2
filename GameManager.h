#pragma once
#include "pch.h"
#include "Field.h"
#include "Player.h"
#include "Card.h"

class GameManager {
private:
    Field gameBoard;
    int currentPlayerIndex;
    bool isGameOver;

    // Колоды карт теперь работают как deque
    std::deque<Card> chanceDeck;
    std::deque<Card> chestDeck;

    int RollDice();
    void PrintPlayerStatus(const Player* player);
    void HandleJailTurn(Player* player);
    void NormalTurn(Player* player);
    void ProcessCell(Player* player, int diceRoll);
    void OfferPurchase(Player* player, Property* property);

    // Передаем дек по ссылке
    void DrawCard(Player* player, std::deque<Card>& deck, const std::string& deckName);

    void InitDecks();
    void CheckWinCondition();
    void NextTurn();

public:
    std::vector<std::unique_ptr<Player>> playersList;

    GameManager();
    void StartGame();
    void GameLoop();
};