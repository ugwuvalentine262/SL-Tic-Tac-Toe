#pragma once

#include <random>

#include "board.hpp"

using Score = int;

class MiniMax {

  mutable std::random_device rd_;
  mutable std::mt19937 rand_;
  mutable std::uniform_int_distribution<int> gen_;

private:

  Score search(const Board& b, Square& best) const {

    Score best_score=-10000;

    if (b.is_terminal()) { return Board::evaluate(b); }

    for (const auto move : Move::Generator()(b))
    {
      Square sq = move.sq_;
      
      auto v = -search(b(move), sq);

      if (  (v>best_score)
          ||((v==best_score) && gen_(rand_))
        )
      {
        best=move.sq_, best_score = v;
      }
    }
    return best_score;
  }

public: 

  Move operator()(const Board& b) const {

    if (b.is_terminal()) {
      std::cerr << " Cannot run MiniMax on a terminal position.\n";
      exit(EXIT_FAILURE);
    }
    Square best_square=9;
    search(b, best_square);
    return best_square;
  }

  MiniMax()
    : rand_(rd_()), gen_(0, 1)
  {}

};