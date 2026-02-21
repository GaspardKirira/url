cmake_minimum_required(VERSION 3.20)
project(url LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(url INTERFACE)
add_library(url::url ALIAS url)

target_include_directories(url INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(url INTERFACE /W4 /permissive-)
else()
  target_compile_options(url INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(url_basic_test tests/test_basic.cpp)
target_link_libraries(url_basic_test PRIVATE url::url)
add_test(NAME url.basic COMMAND url_basic_test)
