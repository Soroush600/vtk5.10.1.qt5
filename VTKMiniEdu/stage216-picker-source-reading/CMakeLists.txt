cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage216 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage216_tests
  Tests/test_stage216.cpp
)
target_include_directories(stage216_tests PRIVATE MiniVTK)
target_link_libraries(stage216_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage216_tests COMMAND stage216_tests)

add_executable(stage216_demo
  Demo/main.cpp
)
target_include_directories(stage216_demo PRIVATE MiniVTK)
target_link_libraries(stage216_demo PRIVATE opengl32 glu32 gdi32)

