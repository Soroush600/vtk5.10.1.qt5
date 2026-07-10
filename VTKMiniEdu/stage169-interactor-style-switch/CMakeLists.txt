cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage169 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage169_tests
  Tests/test_stage169.cpp
)
target_include_directories(stage169_tests PRIVATE MiniVTK)
target_link_libraries(stage169_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage169_tests COMMAND stage169_tests)

add_executable(stage169_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage169_demo PRIVATE MiniVTK)
target_link_libraries(stage169_demo PRIVATE opengl32 glu32 gdi32)
