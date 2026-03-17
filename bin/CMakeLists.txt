# Создаем исполняемый файл
add_executable(hamarc main.cpp)

# Линкуем с нашей библиотекой
target_link_libraries(hamarc PRIVATE arch)

# Указываем пути к заголовочным файлам
target_include_directories(hamarc 
    PUBLIC 
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/lib
)
