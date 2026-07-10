cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage160 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage160_tests
  Tests/test_stage160.cpp
)
target_include_directories(stage160_tests PRIVATE MiniVTK)
target_link_libraries(stage160_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage160_tests COMMAND stage160_tests)

add_executable(stage160_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage160_demo PRIVATE MiniVTK)
target_link_libraries(stage160_demo PRIVATE opengl32 glu32 gdi32)
