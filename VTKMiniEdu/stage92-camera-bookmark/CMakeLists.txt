cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage92 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage92_tests
  Tests/test_stage92.cpp
)
target_include_directories(stage92_tests PRIVATE MiniVTK)
target_link_libraries(stage92_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage92_tests COMMAND stage92_tests)

add_executable(stage92_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage92_demo PRIVATE MiniVTK)
target_link_libraries(stage92_demo PRIVATE opengl32 glu32 gdi32)
