cmake_minimum_required(VERSION 3.16)

project(practica_3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(practica_3 main.cpp
    rle.h
    rle.h rle.cpp
    lz78.h
    lz78.h lz78.cpp
    encriptar.h
    encriptar.h encriptar.cpp
    archivo.h
    archivo.h archivo.cpp

)

include(GNUInstallDirs)
install(TARGETS practica_3
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
