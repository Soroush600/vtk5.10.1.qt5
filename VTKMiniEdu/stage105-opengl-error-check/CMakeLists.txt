cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage105 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage105_tests
  Tests/test_stage105.cpp
)
target_include_directories(stage105_tests PRIVATE MiniVTK)
target_link_libraries(stage105_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage105_tests COMMAND stage105_tests)

add_executable(stage105_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage105_demo PRIVATE MiniVTK)
target_link_libraries(stage105_demo PRIVATE opengl32 glu32 gdi32)
