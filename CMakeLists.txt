cmake_minimum_required(VERSION 3.16)

project(lwe_wireless_crypto_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lwe_wireless_crypto
    src/main.cpp
    src/LWE.cpp
    src/QPSK.cpp
    src/Channel.cpp
    src/Utils.cpp
)

target_include_directories(lwe_wireless_crypto PRIVATE include)

if(MSVC)
    target_compile_options(lwe_wireless_crypto PRIVATE /W4)
else()
    target_compile_options(lwe_wireless_crypto PRIVATE -Wall -Wextra -pedantic)
endif()
