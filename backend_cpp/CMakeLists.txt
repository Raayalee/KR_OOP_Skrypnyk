cmake_minimum_required(VERSION 3.10)
project(TacTickleBackend)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаємо всі заголовкові файли
include_directories(include)

# Додаємо всі вихідні файли
file(GLOB SOURCES "src/*.cpp")

# Створюємо виконуваний файл
add_executable(backend ${SOURCES})

# Для Windows: консольний додаток
if(WIN32)
    set_target_properties(backend PROPERTIES
        WIN32_EXECUTABLE FALSE
    )
endif()
