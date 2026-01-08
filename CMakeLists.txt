cmake_minimum_required(VERSION 3.10.2)

project(funcharmonie VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Change path from /src if needed, or add more directories
file(GLOB_RECURSE sources
        "${CMAKE_SOURCE_DIR}/src/*.cpp"
        )

#find_package(lsp1.2.0 EXACT REQUIRED)
#add_library(funcharmonie PUBLIC lsp::lsp ALIAS lsp)

include(CMakePackageConfigHelpers)

set(INCLUDE_INSTALL_DIR include)
set(LIB_INSTALL_DIR lib)
set(SYSCONFIG_INSTALL_DIR etc)


add_executable(gedw ${sources})

target_compile_options(gedw PRIVATE -g -Wall -pedantic -Wextra)
target_compile_features(gedw PRIVATE cxx_std_23)

target_link_libraries(gedw
  epeg
  lsp)

