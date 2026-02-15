#pragma once

#include <iostream>

#include "board.hpp"
#include "minimax.hpp"
#include "neural.hpp"

class Simulate {

  enum GameResult { DRAW, MINIMAX_WIN, NEURAL_WIN };

public: 
  struct Result {
    const size_t minimax_wins_;
    const size_t minimax_losses_;
    const size_t minimax_draws_;
    const size_t neural_wins_;
    const size_t neural_losses_;
    const size_t neural_draws_;

  public:
    Result(size_t neural_wins, size_t neural_losses, size_t draws)
      : minimax_wins_(neural_losses)
      , minimax_losses_(neural_wins)
      , minimax_draws_(draws)
      , neural_wins_(neural_wins)
      , neural_losses_(neural_losses)
      , neural_draws_(draws)
    {}
  };

private:
  const Neural& neural_;
  const MiniMax minimax_;
  const size_t games_;

private:

  GameResult play_game(bool neural_is_x) const {

    std::stack<Board> boards;

    boards.emplace();

    bool neural_turn = neural_is_x;

    while (!boards.top().is_terminal())
    {
      size_t sq=9;
      Move::List mlist = Move::Generator()(boards.top());

      if (neural_turn)
      { 
        auto result=neural_(boards.top());
        auto best_score=0.0f;

        for (const auto move : mlist)
        {
          if (result[move.sq_]>=best_score) {
            best_score=result[move.sq_];
            sq=move.sq_;
          }
        }
      }
      else
      {
        sq = minimax_(boards.top()).sq_;
      }
      boards.emplace(boards.top()(Move(sq)));
      neural_turn = !neural_turn;
    }

    if (Board::evaluate(boards.top())==0)
    {
      return DRAW;
    }
    else if (( boards.top().is_x_ &&  neural_is_x)
          || (!boards.top().is_x_ && !neural_is_x))
    {
      return MINIMAX_WIN;
    }

    return NEURAL_WIN;
  }

public:

  Result operator()() const {

    std::cout << "\n Minimax Vs Neural Net: " << games_ << " games...\n";

    size_t neural_wins=0;
    size_t neural_losses=0;
    size_t draws=0;

    for (auto g=0ull; g < games_; g++) {
      
      auto game_result = play_game(g % 2);

      if (game_result==DRAW) draws++;
      else if (game_result==MINIMAX_WIN) neural_losses++;
      else if (game_result==NEURAL_WIN) neural_wins++;
    }

    std::puts(" game simulation finished.");

    return Result(neural_wins, neural_losses, draws);
  }

  Simulate(const Neural& neural, size_t games)
    : neural_(neural)
    , games_(games)
  {}

};