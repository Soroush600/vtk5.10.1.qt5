cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage240 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage240_tests
  Tests/test_stage240.cpp
)
target_include_directories(stage240_tests PRIVATE MiniVTK)
target_link_libraries(stage240_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage240_tests COMMAND stage240_tests)

add_executable(stage240_demo
  Demo/main.cpp
)
target_include_directories(stage240_demo PRIVATE MiniVTK)
target_link_libraries(stage240_demo PRIVATE opengl32 glu32 gdi32)