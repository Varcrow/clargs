add_library(clargs clargs.cpp)
add_library(clargs::clargs ALIAS clargs)

target_include_directories(clargs PUBLIC
  $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

target_compile_features(clargs PUBLIC cxx_std_17)
