cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage181 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage181_tests
  Tests/test_stage181.cpp
)
target_include_directories(stage181_tests PRIVATE MiniVTK)
target_link_libraries(stage181_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage181_tests COMMAND stage181_tests)

add_executable(stage181_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage181_demo PRIVATE MiniVTK)
target_link_libraries(stage181_demo PRIVATE opengl32 glu32 gdi32)
