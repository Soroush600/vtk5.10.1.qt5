cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage202 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage202_tests
  Tests/test_stage202.cpp
)
target_include_directories(stage202_tests PRIVATE MiniVTK)
target_link_libraries(stage202_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage202_tests COMMAND stage202_tests)

add_executable(stage202_demo
  Demo/main.cpp
)
target_include_directories(stage202_demo PRIVATE MiniVTK)
target_link_libraries(stage202_demo PRIVATE opengl32 glu32 gdi32)

