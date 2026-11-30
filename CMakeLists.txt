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

if(CLARGS_BUILD_TESTS)
  add_subdirectory(test)
endif()

if(CLARGS_INSTALL)
  include(CMakePackageConfigHelpers)

  install(TARGETS clargs
    EXPORT clargsTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

  install(DIRECTORY include/clargs
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

  install(EXPORT clargsTargets
    NAMESPACE clargs::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/clargs)

  configure_package_config_file(
    cmake/clargsConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/clargsConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/clargs)

  write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/clargsConfigVersion.cmake
    COMPATIBILITY SameMajorVersion)

  install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/clargsConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/clargsConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/clargs)
endif()
