cmake_minimum_required(VERSION 4.1.2)

project(SL-TIC-TAC-TOE)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

set(FeedFwdNet_BUILD_DIR "" CACHE PATH "Path to the build directory of the feed-forward neural network library")
set(FeedFwdNet_DIR ${FeedFwdNet_BUILD_DIR})

message(STATUS "FeedFwdNet_BUILD_DIR = ${FeedFwdNet_BUILD_DIR}")

find_package(FeedFwdNet
  REQUIRED 
  NO_DEFAULT_PATH
)

add_executable(sl_TTT src/main.cpp)

target_link_libraries(sl_TTT PRIVATE FeedFwdNet::feedfwdnet)