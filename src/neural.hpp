#pragma once

#include <string.h>
#include <runtime_assert>

#include "feedfwdnet.hpp"
#include "board.hpp"

struct Neural {

  static nn::Vector vectorize(const Board& b) {
    nn::Vector X(9, 0.0f);
    nn::Vector O(9, 0.0f);
    nn::Vector result(18, 0.0f);

    for (auto s=0ull; s<9; s++) {
      if (b[s]==Board::X) X[s]=1.0;
      else if (b[s]==Board::O) O[s]=1.0;
    }
    nn::Vector& f=b.is_x_? X : O;
    nn::Vector& e=b.is_x_? O : X;

    memcpy((void*)&result[0], (void*)f.data(), sizeof(float)*9);
    memcpy((void*)&result[9], (void*)e.data(), sizeof(float)*9);

    return result;
  }

  using Boards = std::vector<Board>;

  class Propagator {
    nn::MLP::Propagator mlp_;
    nn::Softmax::Propagator sp_;
  public: 

    nn::Matrix forward(const nn::Matrix& X) {
      return sp_.forward(mlp_.forward(X));
    }

    void backward(const nn::Matrix& dEdY) {
      (void)mlp_.backward(sp_.backward(dEdY));
    }

    Propagator(const Neural& neural)
      : mlp_(neural.mlp_)
      , sp_(neural.softmax_)
    {}

  };

private: 
  nn::MLP mlp_;
  nn::Softmax softmax_;

public:

  nn::Vector operator()(const Board& b) const {
    RUNTIME_ASSERT(!b.is_terminal(), "NEURAL-NET CANNOT EVALUATE TERMINAL STATE");
    return nn::Softmax()(mlp_(vectorize(b))).data();
  }

  void save(std::ofstream& ofs) const {
    return mlp_.save(ofs);
  }

  bool load(std::ifstream& ifs) {
    return mlp_.load(ifs);
  }

  nn::Parameters parameters() const {
    return mlp_.parameters();
  }

  Neural()
    : mlp_(new nn::Dense(18, 64)
        ,  new nn::LeakyReLU()
        ,  new nn::Dense(64, 64)
        ,  new nn::LeakyReLU()
        ,  new nn::Dense(64, 9)
      ) 
  {}
};
