cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage06_tests
  Tests/test_stage06.cpp
)
target_include_directories(stage06_tests PRIVATE MiniVTK)
add_test(NAME stage06_tests COMMAND stage06_tests)

add_executable(stage06_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage06_demo PRIVATE MiniVTK)
target_link_libraries(stage06_demo PRIVATE opengl32 glu32 gdi32)
