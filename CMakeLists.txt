cmake_minimum_required(VERSION 3.10.0)
project(Blackjackcli VERSION 0.1.0 LANGUAGES C CXX)


# Path to your Git submodule
set(PDCURSES_SUBMODULE "${CMAKE_CURRENT_SOURCE_DIR}/external/pdcurses")

# Copy the CMakeLists.txt from utils to the submodule folder
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/utils/CMakeLists.txt"
     DESTINATION "${PDCURSES_SUBMODULE}"
     FILE_PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ
)

# Add submodule
add_subdirectory(${PDCURSES_SUBMODULE})


set(SOURCE_FILES 
    src/main.cpp
)

add_executable(Blackjackcli ${SOURCE_FILES})
target_link_libraries(Blackjackcli PRIVATE pdcurses)

