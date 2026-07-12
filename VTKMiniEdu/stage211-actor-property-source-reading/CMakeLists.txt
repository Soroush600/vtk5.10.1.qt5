cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage211 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage211_tests
  Tests/test_stage211.cpp
)
target_include_directories(stage211_tests PRIVATE MiniVTK)
target_link_libraries(stage211_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage211_tests COMMAND stage211_tests)

add_executable(stage211_demo
  Demo/main.cpp
)
target_include_directories(stage211_demo PRIVATE MiniVTK)
target_link_libraries(stage211_demo PRIVATE opengl32 glu32 gdi32)

