#include "../../include/players/Player.hpp"
#include "../../include/core/NimBoard.hpp"

std::optional<Move> Player::requestMove(const NimBoard &board, float dt){
     if(isBot){
          elapsed_ += dt;
          if(elapsed_ < thinkDelay) return std::nullopt;
          return computeOptimalMove(board);
     }
     if(!pendingMove_.has_value()) return std::nullopt;
     Move chosen = *pendingMove_;
     pendingMove_.reset();
     if(!board.isValidMove(chosen)) return std::nullopt;
     return chosen;
}


void Player::resetTurn(){
     elapsed_ = 0, pendingMove_.reset();
}

void Player::submitMove(Move move){
     pendingMove_ = move;
}

Move Player::computeOptimalMove(const NimBoard &board) const{
     const auto &piles = board.piles();
     const int xr = board.nimSum();
     if(xr != 0){
          for(int i = 0; i < (int)piles.size(); i++){
               int target = piles[i] ^ xr;
               if(target < piles[i]){
                    return {i, piles[i] - target};
               }
          }
     }
     for(int i = 0; i < (int)piles.size(); i++){
          if(piles[i] > 0) return {i, 1};
     }
     return {0, 0};
}