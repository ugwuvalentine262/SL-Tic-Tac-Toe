#pragma once

#include <stack>
#include <sstream>
#include <iostream>

#include "board.hpp"
#include "neural.hpp"

inline std::string pretty(const Board& b) {

  std::ostringstream oss;

  constexpr char icon[] = " XO";

  oss << " "
      << icon[b[0]]
      << " | "
      << icon[b[1]]
      << " | "
      << icon[b[2]]

      << "\n-----------\n "

      << icon[b[3]]
      << " | "
      << icon[b[4]]
      << " | "
      << icon[b[5]]

      << "\n-----------\n "

      << icon[b[6]]
      << " | "
      << icon[b[7]]
      << " | "
      << icon[b[8]]
      << "\n";

  return oss.str();
}

class Play {

  const Neural& neural_;

public:

  bool operator()(bool XisAi) const {

    std::puts("NEW GAME!\n");

    std::stack<Board> boards;

    boards.emplace();

    bool ai_turn = XisAi;

    std::cout << pretty(boards.top());

    while (!boards.top().is_terminal())
    {
      size_t sq=9;

      if (ai_turn)
      {    
        auto mlist = Move::Generator()(boards.top());
        auto result=neural_(boards.top());
        auto best_score=0.0f;

        for (const auto move : mlist)
        {
          if (result[move.sq_]>=best_score) {
            best_score=result[move.sq_];
            sq=move.sq_;
          }
        } 

        boards.emplace(boards.top()(Move(sq)));
        std::cout << "Computer Move: " << sq + 1 << std::endl;
        std::cout << std::endl << pretty(boards.top());
      }
      else
      {
        do {
          std::printf("Enter Your Move[1-9]: ");

          sq = getchar() - '1';
          getchar();

          if (!isdigit(sq+'1')) {  return 0; }

        } while (boards.top()[sq]!=Board::NO_PIECE);
        boards.emplace(boards.top()(Move(sq)));
      }
      ai_turn = !ai_turn;
    }

    std::cout << std::endl;

    if (ai_turn) pretty(boards.top());

    if (Board::evaluate(boards.top())==0)
    {
      std::puts("IT'S A DRAW!");
    }
    else if (( boards.top().is_x_ &&  XisAi)
          || (!boards.top().is_x_ && !XisAi))
    {
      std::puts("YOU WIN!");
    }
    else {
      std::puts("YOU LOOSE!");
    }

    std::cout << std::endl;

    return 1;

  }

  Play(const Neural& neural)
    : neural_(neural)
  {}

};