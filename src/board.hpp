#pragma once

#include <algorithm>
#include <cstdint>
#include <array>
#include <string.h>

using Square = size_t;

struct Move {
  const Square sq_;

  struct Generator;
  struct List;

  Move(size_t sq)
    : sq_(sq) 
  {}

  Move()=delete;

  Move(const Move& m)
    : sq_(m.sq_)
  {}
  
};

struct Board {
  enum Piece {NO_PIECE, X, O };

  const std::array<Piece, 9> pc_;
  const bool is_x_;

public:

  static int evaluate(const Board& b) {

    static constexpr int configs[8][3] {
      {0, 1, 2}
    , {3, 4, 5}
    , {6, 7, 8}
    , {0, 3, 6}
    , {1, 4, 7}
    , {2, 5, 8}
    , {0, 4, 8}
    , {2, 4, 6}
    };

    for (const auto& config : configs) {
      if (    b.pc_[config[0]]!=Board::NO_PIECE
          &&  b.pc_[config[0]]==b.pc_[config[1]]
          &&  b.pc_[config[1]]==b.pc_[config[2]])
      {
        return -10000;
      }
    }
    return 0;
  }

  bool is_terminal() const {
    if (!std::count(pc_.begin(), pc_.end(), NO_PIECE))
    {
      return true;
    }

    static constexpr int configs[8][3] {
      {0, 1, 2}
    , {3, 4, 5}
    , {6, 7, 8}
    , {0, 3, 6}
    , {1, 4, 7}
    , {2, 5, 8}
    , {0, 4, 8}
    , {2, 4, 6}
    };

    for (const auto& config : configs) {
      if (pc_[config[0]]!=NO_PIECE&&pc_[config[0]]==pc_[config[1]]&&pc_[config[1]]==pc_[config[2]])
      {
        return true;
      }
    }
    return false;
  }

  Board operator()(const Move& m) const {
    static constexpr Piece side_[] {O, X};
    Piece pc[9];
    memcpy((void*)pc, (void*)pc_.data(), sizeof(pc));
    pc[m.sq_] = side_[is_x_];
    return Board(pc, !is_x_);
  }

  Piece operator[](size_t idx) const {
    return pc_.at(idx);
  }

  Piece operator()(size_t row, size_t col) const {
    return pc_.at(row * 3 + col);
  }

  Board()
    : pc_{NO_PIECE, NO_PIECE, NO_PIECE, NO_PIECE, NO_PIECE, NO_PIECE, NO_PIECE, NO_PIECE, NO_PIECE}
    , is_x_(true)
  {}

  Board(const Board& b)
    : pc_{b.pc_[0], b.pc_[1], b.pc_[2], b.pc_[3], b.pc_[4], b.pc_[5], b.pc_[6], b.pc_[7], b.pc_[8]}
    , is_x_(b.is_x_)
  {}

private: 
  
  Board(const Piece pc[], bool is_x)
    : pc_ {pc[0], pc[1], pc[2], pc[3], pc[4], pc[5], pc[6], pc[7], pc[8]}
    , is_x_(is_x)
  {}

};

class Move::List {

public:

  class iterator {
    const Square *p_;
  public:
    Move operator*() const { return *p_; }
    bool operator!=(const iterator& it) const {
      return p_!=it.p_;
    }
    void operator++() { p_++; }
    iterator(const Square *s)
      : p_(s)
    {}
  };

private:

  Square list_[9];
  size_t count_;

public:

  Move operator[](size_t idx) const {
    return list_[idx];
  }

  iterator end() const { return list_+count_; }
  iterator begin() const { return list_; }

  size_t size() const { return count_; }

  List(const Square list[], size_t count)
    : list_ {}
    , count_ (count)
  {
    memcpy((void*)list_, (void*)list, sizeof(Square)*count_);
  }

  List()=delete;

  List(const List& L)
    : List(L.list_, L.count_)
  {}

};

struct Move::Generator {
  List operator()(const Board& b) const {
    Square list[9], *last=list;
    for (Square s=0ull; s < 9ull; s++) {
      if (b[s]==Board::NO_PIECE) { *last++ = s; }
    }
    return List(list, last - list);
  };
};
