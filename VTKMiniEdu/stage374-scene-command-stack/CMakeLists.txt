cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage374 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage374_tests
  Tests/test_stage374.cpp
)
target_include_directories(stage374_tests PRIVATE MiniVTK)
target_link_libraries(stage374_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage374_tests COMMAND stage374_tests)

add_executable(stage374_demo
  Demo/main.cpp
)
target_include_directories(stage374_demo PRIVATE MiniVTK)
target_link_libraries(stage374_demo PRIVATE opengl32 glu32 gdi32)