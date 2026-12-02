add_library(
    NeuralNetwork_lib
    NeuralNetwork.cpp
    NeuralNetwork.h
)

add_library(
    GoGame_lib
    GoGame.h
    GoGame.cpp
)

add_library(
    TrainLib
    GoTraining.cpp
    GoTraining.h
)

target_link_libraries(TrainLib PUBLIC NeuralNetwork_lib GoGame_lib)

target_include_directories(NeuralNetwork_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(GoGame_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(NeuralNetworkSpeedTest SpeedTest.cpp)
target_link_libraries(NeuralNetworkSpeedTest PUBLIC NeuralNetwork_lib)

add_executable(TrainingGoMain main.cpp)
target_link_libraries(TrainingGoMain PUBLIC TrainLib)

add_executable(BenchmarkGo benchmark_go.cpp)
target_link_libraries(BenchmarkGo PUBLIC GoGame_lib)