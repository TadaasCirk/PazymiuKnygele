cmake_minimum_required(VERSION 3.16)
project(PazymiuKnygele LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_executable(PazymiuKnygele
    src/main.cpp
    src/Studentas.cpp
    src/Generatorius.cpp
    src/Failai.cpp
    src/Ivestis.cpp
    src/Analize.cpp
    src/Atmintis.cpp
)

if(MSVC)
    target_compile_options(PazymiuKnygele PRIVATE /W4)
else()
    target_compile_options(PazymiuKnygele PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    target_link_libraries(PazymiuKnygele PRIVATE psapi)
endif()

target_include_directories(PazymiuKnygele PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Pavyzdinis duomenu failas nukopijuojamas i build kataloga
configure_file(${CMAKE_SOURCE_DIR}/kursiokai.txt ${CMAKE_BINARY_DIR}/kursiokai.txt COPYONLY)
