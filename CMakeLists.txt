cmake_minimum_required(VERSION 3.25)
project(binbook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

add_library(boost_headers INTERFACE)
if(BOOST_ROOT)
  target_include_directories(boost_headers SYSTEM INTERFACE "${BOOST_ROOT}")
else()
  include(FetchContent)
  FetchContent_Declare(boost
    URL      https://archives.boost.io/release/1.93.0/source/boost_1_93_0.tar.bz2
    URL_HASH SHA256=f398a9271c363c7a6bb51f57734db9226dd8a89be2bad6792ba906c9e5b0febb
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
  FetchContent_MakeAvailable(boost)
  target_include_directories(boost_headers SYSTEM INTERFACE "${boost_SOURCE_DIR}")
endif()

find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)

option(SANITIZE "ASan + UBSan" OFF)

include(FetchContent)
FetchContent_Declare(
  simdjson 
  GIT_REPOSITORY https://github.com/simdjson/simdjson.git
  GIT_TAG v5.5.0
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(simdjson)

add_executable(binbook src/main.cpp)
target_link_libraries(binbook PRIVATE boost_headers OpenSSL::SSL OpenSSL::Crypto Threads::Threads simdjson::simdjson)
target_compile_options(binbook PRIVATE -Wall -Wextra -Wpedantic)
if(SANITIZE)
  target_compile_options(binbook PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(binbook PRIVATE -fsanitize=address,undefined)
endif()

enable_testing()

add_executable(util_test tests/util_test.cpp)
target_include_directories(util_test PRIVATE src)
target_compile_options(util_test PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME util_test COMMAND util_test)
