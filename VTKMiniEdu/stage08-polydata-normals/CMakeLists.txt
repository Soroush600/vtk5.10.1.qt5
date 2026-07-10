cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage08_tests
  Tests/test_stage08.cpp
)
target_include_directories(stage08_tests PRIVATE MiniVTK)
add_test(NAME stage08_tests COMMAND stage08_tests)

add_executable(stage08_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage08_demo PRIVATE MiniVTK)
target_link_libraries(stage08_demo PRIVATE opengl32 glu32 gdi32)
