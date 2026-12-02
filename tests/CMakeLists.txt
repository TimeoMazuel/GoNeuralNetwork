include(GoogleTest)

add_executable(NeuralNetworkTests NeuralNetworkTests.cpp)
target_link_libraries(NeuralNetworkTests PUBLIC NeuralNetwork_lib GTest::gtest_main)

add_executable(GoTests test_go.cpp)
target_link_libraries(GoTests PUBLIC GoGame_lib GTest::gtest_main)

gtest_discover_tests(NeuralNetworkTests)
gtest_discover_tests(GoTests)