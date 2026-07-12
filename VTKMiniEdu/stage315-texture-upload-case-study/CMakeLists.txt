cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage315 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage315_tests
  Tests/test_stage315.cpp
)
target_include_directories(stage315_tests PRIVATE MiniVTK)
target_link_libraries(stage315_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage315_tests COMMAND stage315_tests)

add_executable(stage315_demo
  Demo/main.cpp
)
target_include_directories(stage315_demo PRIVATE MiniVTK)
target_link_libraries(stage315_demo PRIVATE opengl32 glu32 gdi32)