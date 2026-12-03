# Project title: Go neural network

This project takes the classic chinese game go and a neural network implementation and attempts to create an alritifical intelligence
model to automatically play the game with some level of intelligence. The network uses darwism to compare the base network with a slighlty altered version of the network, and makes them play Go against each other. Whichever one wins becomes the new primary network,
and it continues on the very same cycle, until an ai of sufficient capability is created.

## Instructions
### Project requirements
1. Use a minimum of C++23
2. Use a minimum of CMake version 3.16

### Building
1. Navigate to the project directory
2. Run `cmake -B <build-directory>` (Change the `<build-directory>` to your build direction. Do not include the `<>`)
3. Run `cmake --build build` (Change the `<build-directory>` to the same directory as the previous command. Do not include the `<>`)

### Base project
1. Run `./<build-directory>/src/TrainingGoMain`
2. Follow the instructions on the project

### Tests
1. Run `./<build-directory>/tests/NeuralNetworkTests`
2. Run `./<build-directory>/tests/GoGame_lib`

## speed tests

### Neural network
1. Run `./<build-directory>/src/NeuralNetworkSpeedTest`

### Go
1. Run `./<build-directory>/src/BenchmarkGo`

## Beyond the Requirements
For going beyond the requirements, my team did an enhanced version of darwinism. For the regular darwinism, it requires simply having a base neural network and a slightly altered version. For going beyond the requirements, instead, you can have a "batch" of neural networks. In the `TrainingGoMain` project, there is a section that mentions this "batch" options when you choose to train. This option allows you to define any amount of networks, which fight each other in a tournament bracket to pick the best network. This allows for much finer nitpicking of networks at later stages, so that it can be as close to perfect as possible, which adds more depth to the project. This took learning how big neural networks train, and how to best create methods
that do this efficiently without wasting time.

I Used AI VsCode Aid for the GoGame.h and GoGame.cpp corrections (Emir Cicek)



