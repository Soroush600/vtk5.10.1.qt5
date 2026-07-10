cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage76 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage76_tests
  Tests/test_stage76.cpp
)
target_include_directories(stage76_tests PRIVATE MiniVTK)
target_link_libraries(stage76_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage76_tests COMMAND stage76_tests)

add_executable(stage76_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage76_demo PRIVATE MiniVTK)
target_link_libraries(stage76_demo PRIVATE opengl32 glu32 gdi32)
