cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage151 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage151_tests
  Tests/test_stage151.cpp
)
target_include_directories(stage151_tests PRIVATE MiniVTK)
target_link_libraries(stage151_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage151_tests COMMAND stage151_tests)

add_executable(stage151_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage151_demo PRIVATE MiniVTK)
target_link_libraries(stage151_demo PRIVATE opengl32 glu32 gdi32)
