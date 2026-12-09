#pragma once

#include <vector>
#include "Move.hpp"

class NimBoard{
public:
     NimBoard() = default;
     void initCustom(std::vector<int> piles);
     void initRandom(int minPiles, int maxPiles, int minBlocks, int maxBlock);
     const std::vector<int> &piles() const;
     int pileCount() const;
     bool isValidMove(const Move &move) const;
     bool isGameOver() const;
     int nimSum() const;
     bool applyMove(const Move &move);
private:
     std::vector<int> piles_;
};