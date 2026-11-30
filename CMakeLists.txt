cmake_minimum_required(VERSION 3.21)
project(clargs
  VERSION 0.1.0
  DESCRIPTION "Minimal command-line argument parser"
  LANGUAGES CXX)

include(GNUInstallDirs)

if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_CXX_EXTENSIONS OFF)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

option(CLARGS_BUILD_TESTS "Build clargs tests" ${PROJECT_IS_TOP_LEVEL})
option(CLARGS_INSTALL "Generate install rules" ${PROJECT_IS_TOP_LEVEL})

add_subdirectory(src)

if (CLARGS_BUILD_TESTS)
  add_subdirectory(test)
endif()

