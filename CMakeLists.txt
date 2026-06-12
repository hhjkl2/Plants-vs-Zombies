cmake_minimum_required(VERSION 3.10)
project(PlantsVsZombies VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ------------------------------------------------------------
#  Static SFML — avoid DLL ABI issues with libstdc++
# ------------------------------------------------------------
set(SFML_STATIC_LIBRARIES TRUE)

find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

if(NOT SFML_FOUND)
    # Try user-specified SFML_DIR
    if(DEFINED SFML_DIR)
        find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
    endif()

    # Try the pre-built MinGW SFML we bundled
    if(NOT SFML_FOUND AND EXISTS "${CMAKE_SOURCE_DIR}/sfml/SFML-2.6.1/lib/cmake/SFML")
        set(SFML_DIR "${CMAKE_SOURCE_DIR}/sfml/SFML-2.6.1/lib/cmake/SFML")
        find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
    endif()
endif()

if(NOT SFML_FOUND)
    message(FATAL_ERROR
        "SFML not found.\n"
        "Pass -DSFML_DIR=path/to/SFML/lib/cmake/SFML to cmake.\n"
        "Or download SFML 2.6.1 MinGW build from https://www.sfml-dev.org/")
endif()

# ------------------------------------------------------------
#  Source files
# ------------------------------------------------------------
file(GLOB_RECURSE SOURCES src/*.cpp)

add_executable(pvz ${SOURCES})
target_include_directories(pvz PRIVATE src)

# SFML_STATIC tells SFML headers we're linking statically
target_compile_definitions(pvz PRIVATE SFML_STATIC)

# Manually add SFML include dir (pre-built static targets lack INTERFACE_INCLUDE_DIRECTORIES)
# SFML_DIR is e.g. .../sfml/SFML-2.6.1/lib/cmake/SFML → root is 3 levels up
get_filename_component(SFML_ROOT "${SFML_DIR}/../../.." ABSOLUTE)
target_include_directories(pvz PRIVATE "${SFML_ROOT}/include")
message(STATUS "SFML include: ${SFML_ROOT}/include")

# Link SFML static libraries (target names are sfml-xxx, NOT sfml-xxx-s)
# SFML_STATIC_LIBRARIES=TRUE makes find_package resolve to static .a files automatically.
target_link_libraries(pvz PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)

# ------------------------------------------------------------
#  Copy font to build directory
# ------------------------------------------------------------
if(EXISTS "${CMAKE_SOURCE_DIR}/assets/font.ttf")
    add_custom_command(TARGET pvz POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/assets/font.ttf"
        "$<TARGET_FILE_DIR:pvz>/font.ttf"
        COMMENT "Copying font.ttf to build directory"
    )
endif()

# ------------------------------------------------------------
#  Optional: suppress console window on Windows
# ------------------------------------------------------------
if(WIN32)
    set_target_properties(pvz PROPERTIES
        WIN32_EXECUTABLE FALSE   # Keep console for debugging; set TRUE to hide
    )
endif()
