cmake_minimum_required(VERSION 4.0)
project(Telefoniczna_Ksiazka C)

set(CMAKE_C_STANDARD 11)

add_executable(Telefoniczna_Ksiazka main.c
        kontakt.h
        kontakt.c)
