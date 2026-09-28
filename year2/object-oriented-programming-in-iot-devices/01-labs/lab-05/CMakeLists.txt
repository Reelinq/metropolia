cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(lab5ng C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(lab5ng
	main.cpp
	GPIOPin.cpp
	ButtonLedPair.cpp
)

target_link_libraries(lab5ng
	pico_stdlib
)

pico_add_extra_outputs(lab5ng)
