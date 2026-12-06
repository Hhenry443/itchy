cmake_minimum_required(VERSION 3.23)

project(Itchy)

add_executable(Itchy)
target_compile_options(Itchy PRIVATE -Wall -Werror -g)

target_sources(Itchy
  PRIVATE
    src/main.cpp
)
