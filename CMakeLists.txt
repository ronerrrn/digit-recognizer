cmake_minimum_required(VERSION 3.16)

# Название проекта и язык
project(DigitRecognizer LANGUAGES CXX)

# Стандарт C++23 
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем максимальную оптимизацию в Release-сборке (критично для скорости нейросети)
if(NOT MSVC)
    set(CMAKE_CXX_FLAGS_RELEASE "-O3")
endif()

# Собираем все .cpp файлы из папки src/ (при добавлении новых файлов нужно перезапустить генерацию CMake)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# Создаем исполняемый файл
add_executable(recognizer ${SOURCES})

# Включаем строгие предупреждения компилятора для своего кода
if(MSVC)
    target_compile_options(recognizer PRIVATE /W4)
else()
    target_compile_options(recognizer PRIVATE -Wall -Wextra -Wpedantic)
endif()

#
# Собственные заголовки - проверяются со всеми предупреждениями
#target_include_directories(recognizer PRIVATE
#    "${CMAKE_CURRENT_SOURCE_DIR}/include"
#)

# Сторонние библиотеки (SYSTEM отключает для них предупреждения компилятора)
#target_include_directories(recognizer SYSTEM PRIVATE
#    "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
#)
#


# Автоматически копируем папку data/ рядом с скомпилированным .exe
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/data" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

