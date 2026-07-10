cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage146 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage146_tests
  Tests/test_stage146.cpp
)
target_include_directories(stage146_tests PRIVATE MiniVTK)
target_link_libraries(stage146_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage146_tests COMMAND stage146_tests)

add_executable(stage146_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage146_demo PRIVATE MiniVTK)
target_link_libraries(stage146_demo PRIVATE opengl32 glu32 gdi32)
