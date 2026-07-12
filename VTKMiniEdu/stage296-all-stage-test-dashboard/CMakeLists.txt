cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage296 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage296_tests
  Tests/test_stage296.cpp
)
target_include_directories(stage296_tests PRIVATE MiniVTK)
target_link_libraries(stage296_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage296_tests COMMAND stage296_tests)

add_executable(stage296_demo
  Demo/main.cpp
)
target_include_directories(stage296_demo PRIVATE MiniVTK)
target_link_libraries(stage296_demo PRIVATE opengl32 glu32 gdi32)