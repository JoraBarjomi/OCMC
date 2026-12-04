cmake_minimum_required(VERSION 3.20)
project(lab1 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Python3 COMPONENTS Interpreter Development NumPy REQUIRED)
include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${Python3_INCLUDE_DIRS} ${Python3_NumPy_INCLUDE_DIRS})

find_package(Armadillo REQUIRED)

add_executable(rgr rgr.cpp)

target_link_libraries(rgr PRIVATE Python3::Python Python3::NumPy ${ARMADILLO_LIBRARIES})