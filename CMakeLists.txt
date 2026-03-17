cmake_minimum_required(VERSION 3.20)

project(
    labwork4
    VERSION 1.0
    DESCRIPTION "C++ Year 2025 Labwork4"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Добавляем поддиректории
add_subdirectory(lib)
add_subdirectory(bin)

# Включаем тестирование и добавляем tests
enable_testing()
add_subdirectory(tests)