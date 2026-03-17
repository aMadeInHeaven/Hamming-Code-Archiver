# Создаем библиотеку
add_library(arch 
    ArgParser.cpp 
    HCoder.cpp 
    Archiver.cpp
)

# Указываем заголовочные файлы
target_include_directories(arch 
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}
)
