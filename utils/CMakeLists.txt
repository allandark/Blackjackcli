cmake_minimum_required(VERSION 3.10)
project(pdcurses C)

# Core sources
file(GLOB PDCURSES_CORE
    pdcurses/*.c
)

# Pick the backend (here wincon for Windows console)
file(GLOB PDCURSES_BACKEND
    wincon/*.c
)



add_library(pdcurses STATIC ${PDCURSES_CORE} ${PDCURSES_BACKEND})
if(MSVC)
    target_compile_options(pdcurses PRIVATE
        /wd4244  # conversion possible loss of data
        /wd4267  # size_t -> int truncation
        /wd4996  # deprecated functions like GetVersion
    )
endif()
target_compile_definitions(pdcurses PRIVATE _CRT_SECURE_NO_WARNINGS)
target_include_directories(pdcurses PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/wincon
)