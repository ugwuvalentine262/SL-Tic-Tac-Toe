# SUPERVISED-LEARNING-TIC-TAC-TOE (SL-TIC-TAC-TOE)

  Copyright (c) 2026 Ugwu Valentine Nnannaya. All rights reserved.

  This project is licensed under the **MIT License**. See LICENSE.txt file for more details.

## Overview 
   
   This project aims to train a feed-forward neural neural network to be able to play the
   game of tic-tac-toe. The neural network is trained via a supervised learning mechanism where
   an in-built minimax engine is used to get the best move for all randomly generated 
   board configurations.

## Build 

  Ensure to build the neural network library https://github.com/ugwuvalentine262/feedfwdnet.git 
  before building this project.

  ```bash
  # Clone the project
  $ git clone https://github.com/ugwuvalentine262/SL-Tic-Tac-Toe.git
  # Go to the library root directory
  $ cd SL-Tic-Tac-Toe
  
  # Generate build files for the project
  # FeedFwdNet_BUILD_DIR should point to the build directory of the neural network library
  $ cmake -S . -B build -DFeedFwdNet_BUILD_DIR="../feedfwdnet/build" -DCMAKE_BUILD_TYPE=Release
  # Build the project
  $ cmake --build build --config Release
  ```

## Usage

  Make sure you specify either of these command line arguments: 

  1) --train: Trains the underlying neural network model for a certain number of epochs.
  2) --play: Play a friendly match against the AI neural net.
  3) --simulate: AI neural net competes against brute-force minimax.

## Results

  The best neural network model showed an epoch-wise accuracy of approximately 0.74

  ![](docs/images/sl_TTT_train.png)

  Playing the neural network against an AI powered by the minimax algorithm also showed
  impressive results, although the minimax algorithm was still superior to the neural network
  model.

  ![](docs/images/sl_TTT_simulate.png)

  This is also a screenshot of a user playing against the trained MLP model.
  
  ![](docs/images/sl_TTT_play.png)