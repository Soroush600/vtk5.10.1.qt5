cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage81 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage81_tests
  Tests/test_stage81.cpp
)
target_include_directories(stage81_tests PRIVATE MiniVTK)
target_link_libraries(stage81_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage81_tests COMMAND stage81_tests)

add_executable(stage81_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage81_demo PRIVATE MiniVTK)
target_link_libraries(stage81_demo PRIVATE opengl32 glu32 gdi32)
