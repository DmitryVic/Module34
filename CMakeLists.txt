cmake_minimum_required(VERSION 3.16)
project(ComplexConceptExample LANGUAGES CXX)

# Требуем C++20 (concepts доступны в C++20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(complex_concept_example main.cpp)