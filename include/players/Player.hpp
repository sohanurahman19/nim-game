#pragma once
#include <optional>
#include <string>
#include "../core/Move.hpp"

class NimBoard;

class Player {
public:
     explicit Player(std::string name) : name_(std::move(name)) {}
     virtual ~Player() = default;

     const std::string& name() const { return name_; }

     virtual bool isHuman() const = 0;
     virtual std::optional<Move> requestMove(const NimBoard& board, float dt) = 0;
     virtual void resetTurn() {}

private:
     std::string name_;
};