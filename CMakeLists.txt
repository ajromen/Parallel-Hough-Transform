cmake_minimum_required(VERSION 3.20)
project(Parallel-Hough-Transform LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)

find_package(TBB REQUIRED)

file(GLOB_RECURSE SOURCES src/*.cpp)
add_executable(Parallel-Hough-Transform ${SOURCES}
        include/Options.h
        src/Options.cpp)

target_include_directories(Parallel-Hough-Transform
        PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/external/CLI11/include
)

target_link_libraries(Parallel-Hough-Transform PRIVATE TBB::tbb)

option(TEST_MODE "Enable internal tests" OFF)
if(TEST_MODE)
    target_compile_definitions(Parallel-Hough-Transform PRIVATE TEST_MODE)
endif()