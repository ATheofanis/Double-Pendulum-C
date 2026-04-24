cmake_minimum_required(VERSION 3.20)
project(Double-Pendulum C)

set(CMAKE_C_STANDARD 99)


list(APPEND CMAKE_PREFIX_PATH "C:/msys64/mingw64")

find_package(raylib REQUIRED)


add_executable(${PROJECT_NAME} main.c)

target_link_libraries(${PROJECT_NAME} raylib)