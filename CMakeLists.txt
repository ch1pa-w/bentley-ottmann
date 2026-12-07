cmake_minimum_required(VERSION 3.20)
project(bentley_ottmann LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_executable(bentley
  src/main.cpp
  src/BentleyOttman.cpp
  src/DataStructures.cpp
  src/NaiveParall.cpp)
target_include_directories(bentley PRIVATE include)
