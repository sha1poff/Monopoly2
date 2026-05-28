#include "Player.h"

Player::Player(int id, std::string name)
    : playerId(id), playerName(name), balance(1500), currentPosition(0), isInJail(false), turnsInJail(0) {
}

void Player::Move(int steps) {
    currentPosition = (currentPosition + steps) % 40;
}

void Player::ChangeBalance(int amount) { balance += amount; }

void Player::GoToJail() {
    isInJail = true;
    turnsInJail = 0;
    currentPosition = 10;
}

void Player::ReleaseFromJail() {
    isInJail = false;
    turnsInJail = 0;
}

void Player::IncrementJailTurn() { turnsInJail++; }

int Player::GetId() const { return playerId; }
int Player::GetPosition() const { return currentPosition; }
int Player::GetBalance() const { return balance; }
std::string Player::GetName() const { return playerName; }
bool Player::IsInJail() const { return isInJail; }
int Player::GetTurnsInJail() const { return turnsInJail; }