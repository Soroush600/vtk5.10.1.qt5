cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage239 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage239_tests
  Tests/test_stage239.cpp
)
target_include_directories(stage239_tests PRIVATE MiniVTK)
target_link_libraries(stage239_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage239_tests COMMAND stage239_tests)

add_executable(stage239_demo
  Demo/main.cpp
)
target_include_directories(stage239_demo PRIVATE MiniVTK)
target_link_libraries(stage239_demo PRIVATE opengl32 glu32 gdi32)