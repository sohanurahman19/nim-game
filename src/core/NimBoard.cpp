#include "../../include/core/NimBoard.hpp"
#include <random>

void NimBoard::initCustom(std::vector<int> piles){
     for(auto &val : piles) val = std::max(0, val);
     piles_ = std::move(piles);
}

void NimBoard::initRandom(int minPiles, int maxPiles, int minBlocks, int maxBlocks){
     minPiles = std::max(minPiles, 1);
     maxPiles = std::max(minPiles, maxPiles);
     minBlocks = std::max(minBlocks, 1);
     maxBlocks = std::max(minBlocks, maxBlocks);

     static std::mt19937 rng(std::random_device{}());
     std::uniform_int_distribution<int> pileDist(minPiles, maxPiles);
     std::uniform_int_distribution<int> blockDist(minBlocks, maxBlocks);
     
     int n = pileDist(rng);
     piles_.resize(n);
     for(int i = 0; i < n; i++) piles_[i] = blockDist(rng);
}

const std::vector<int> &NimBoard::piles() const { return piles_; }

int NimBoard::pileCount() const { return (int)piles_.size(); };

bool NimBoard::isValidMove(const Move &move) const{
     if(move.pile_index < 0 || move.pile_index >= pileCount()) return false;
     if(move.count <= 0 || move.count > piles_[move.pile_index]) return false;
     return true;
}

bool NimBoard::isGameOver() const{
     for(auto si : piles_) if(si > 0) return false;
     return true;
}

int NimBoard::nimSum() const{ int xr = 0; for(auto val : piles_) xr ^= val; return xr;}

bool NimBoard::applyMove(const Move &move){
     if(!isValidMove(move)) return false;
     piles_[move.pile_index] -= move.count;
     return true;
}