#pragma once

#include <random>
#include <stack>
#include <iomanip>
#include <iostream>
#include <fstream>
#include <deque>
#include <runtime_assert>

#include "neural.hpp"
#include "board.hpp"
#include "minimax.hpp"

struct Dataset {
  struct Sample {
    nn::Vector x_, y_;

  private: 
    static nn::Vector Y(const Move& mov) {
      nn::Vector result(9, 0.0f);
      result[mov.sq_]=1.0f;
      return result;
    }

    static nn::Vector X(const Board& brd) {
      RUNTIME_ASSERT(!brd.is_terminal(), "NEURAL-NET CANNOT EVALUATE TERMINAL STATE");
      return Neural::vectorize(brd);
    }

  public:

    Sample(const Board& brd, const Move& mov)
      : x_(X(brd))
      , y_(Y(mov))
    {}
  };

  using Samples = std::deque<Sample>;

private:
  Samples samples_;
public:

  const Sample& operator[](size_t idx) const {
    return samples_[idx];
  }

  size_t size() const {
    return samples_.size();
  }

  void shuffle() {

    std::random_device rd_;
    std::mt19937 rand_(rd_());
    std::uniform_int_distribution<int> gen_(0, 1);

    for (auto i =1ull; i < (samples_.size() - 1); i++)
    {
      if (gen_(rand_)) {
        std::swap(samples_[i], samples_[i+1]);
      } else {
        std::swap(samples_[i], samples_[i-1]);
      }
    }
  }

  Dataset(const size_t data_size)
    : samples_ {}
  {
    std::random_device rd_;
    std::mt19937 rand_(rd_());
    std::uniform_int_distribution<size_t> gen_(0, 8);

    std::cout << "\nGenerating training data with " << data_size << " samples...";

    while (samples_.size()<data_size) {

      std::stack<Board> boards;
      std::stack<Move> moves;

      boards.emplace();

      while (!boards.top().is_terminal()) {

        const auto& brd = boards.top();

        Move::List mlist = Move::Generator()(brd);
        
        moves.emplace(MiniMax()(brd));

        boards.emplace(brd(mlist[gen_(rand_) % mlist.size()]));
      }

      do {
        boards.pop(), samples_.emplace_back(boards.top(), moves.top()), moves.pop();
      } while(samples_.size()<data_size&&moves.size()>1);

    }

    std::puts("\nfinished generating training data!");
  }

};

class TrainUtility {

  Neural::Propagator neural_;
  const size_t batch_size_;

  Dataset dataset_;

  nn::AdaptiveMomentEstimation optimizer_;
  nn::CategoricalAccuracy accuracy_;
  nn::CCEWithLogits loss_;

private:
  
  void oneIteration(const nn::Batch& X, const nn::Batch& Y) {

    const auto logits = neural_.forward(X);

    accuracy_.calculate(nn::Softmax()(logits), Y);
    loss_.calculate(logits, Y);

    neural_.backward(loss_.grad());

    optimizer_.step();
    optimizer_.zero_grad();
  }

public: 

  void oneEpoch(size_t id) {

    std::cout << std::fixed << std::setprecision(6);

    dataset_.shuffle();
    accuracy_.reset();
    loss_.reset();

    for (auto i=0ull; i < dataset_.size(); ) {

      nn::Batch X, Y;

      while (i < dataset_.size() && X.size()<batch_size_)
      {
        X.emplace_back(dataset_[i].x_);
        Y.emplace_back(dataset_[i].y_);
        i++;
      }

      oneIteration(X, Y);
    }

    std::cout << "epoch: "
              << std::setw(3)
              << id 
              << " cce: "
              << std::setw(8) 
              << loss_.average()
              << " accuracy: "
              << std::setw(8) 
              << accuracy_.average()
              << std::endl;

  }

  TrainUtility(const Neural& neural, size_t no_of_samples, size_t batch_size)
    : neural_(neural)
    , batch_size_(batch_size)
    , dataset_(no_of_samples)
    , optimizer_(neural.parameters(), 0.001)
  {}

};