cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage171 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage171_tests
  Tests/test_stage171.cpp
)
target_include_directories(stage171_tests PRIVATE MiniVTK)
target_link_libraries(stage171_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage171_tests COMMAND stage171_tests)

add_executable(stage171_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage171_demo PRIVATE MiniVTK)
target_link_libraries(stage171_demo PRIVATE opengl32 glu32 gdi32)
