#pragma once
#include <optional>
#include <string>
#include "../core/Move.hpp"

class NimBoard;

class Player {
private:
     Move computeOptionalMove(const NimBoard &board) const;
     float elapsed_ = 0.0f;
     std::optional<Move> pendingMove_;
public:
     std::string name = "Player";
     bool isBot = false;
     float thinkDelay = 0.5f;
     Player() = default;
     Player(std::string playerName, bool bot = false, float delay = 0.5f) 
          :    name(playerName), isBot(bot), thinkDelay(delay) { };
     std::optional<Move> requestMove(const NimBoard &board, float dt);
     void resetTurn();
     void submitMove(Move move);
};