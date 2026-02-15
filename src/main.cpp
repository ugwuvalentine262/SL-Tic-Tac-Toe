#include <iostream>
#include <iomanip>
#include <string.h>
#include <fstream>

#include "simulate.hpp"
#include "play.hpp"
#include "neural.hpp"
#include "train.hpp"

int main(int argc, char *argv[]) 
{
  Neural neural;

  std::cout << "\nNeural network initialized with " 
            << neural.parameters().count() 
            << " parameters.\n";

  if (argc==1) {
    std::cerr << "Specify Command-line arguments: <--train|--play|--simulate>\n";
    return 0;
  }
  
  else if (!strcmp(argv[1], "--train")) {

    const size_t epochs=200;
    std::ofstream ofs("nnfile", std::ios::binary);
    TrainUtility train(neural, 20000, 20);

    std::puts("\nTraining...");

    std::cout << "Epochs: " << epochs << "\n\n";

    for (auto e=1ull; e <= epochs; e++) 
    {
      train.oneEpoch(e);
    }

    neural.save(ofs);
    std::puts("\nFinished training!\nNeural network parameters save to 'nnfile'.");
  }

  else if (!strcmp(argv[1], "--play")) {

    std::ifstream ifs("nnfile", std::ios::binary);
    Play play(neural);

    if (neural.load(ifs)) {
      for (auto i=0; play(i%2); i++);
    } else {
      std::cerr << "\nUnable to load neural network from 'nnfile'" << std::endl;
      exit(EXIT_FAILURE);
    }
  }

  else if (!strcmp(argv[1], "--simulate")) {

    const size_t games = 1000;
    std::ifstream ifs("nnfile", std::ios::binary);
    Simulate simulate(neural, games);

    if (!neural.load(ifs)) {
      std::cerr << "\nUnable to load neural network from 'nnfile'" << std::endl;
      exit(EXIT_FAILURE);
    }

    Simulate::Result result(simulate());

    std::puts("----------------------------------");
    std::puts("     AI     |  WIN  | DRAW | LOSS ");
    std::puts("----------------------------------");

    std::cout 
    
      << "  Minimax   | " 
      << std::setw(4)
      << result.minimax_wins_
      << "  | "
      << std::setw(4)
      << result.minimax_draws_
      << " | "
      << std::setw(4)
      << result.minimax_losses_
      << "\n Neural Net | "
      << std::setw(4)
      << result.neural_wins_
      << "  | "
      << std::setw(4)
      << result.neural_draws_
      << " | "
      << std::setw(4)
      << result.neural_losses_
      << std::endl;

    std::puts("----------------------------------");
  }

  else {
    std::cerr << "Specify Command-line arguments: <--train|--play|--simulate>\n";
  }

}