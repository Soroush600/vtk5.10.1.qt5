cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage248 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage248_tests
  Tests/test_stage248.cpp
)
target_include_directories(stage248_tests PRIVATE MiniVTK)
target_link_libraries(stage248_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage248_tests COMMAND stage248_tests)

add_executable(stage248_demo
  Demo/main.cpp
)
target_include_directories(stage248_demo PRIVATE MiniVTK)
target_link_libraries(stage248_demo PRIVATE opengl32 glu32 gdi32)