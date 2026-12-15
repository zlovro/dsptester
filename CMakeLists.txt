cmake_minimum_required(VERSION 3.31)
project(dsptester)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# This assumes the SDL source is available in external/SDL
add_subdirectory(external/SDL EXCLUDE_FROM_ALL)

add_link_options(-Wl,-Map=memory.map)

file(GLOB_RECURSE srcFiles
        "src/*.h"
        "src/*.hpp"
        "src/*.c"
        "src/*.cpp"
)

# Create your game executable target as usual
add_executable(dsptester WIN32
        ${srcFiles}
        external/font/fontOut.c
        src/zavrsni-h5/pedals/pedal_wah.c
        src/zavrsni-h5/pedals/pedal_wah.h
        src/zavrsni-h5/audiofx/fx_wah.c
        src/zavrsni-h5/audiofx/fx_wah.h
)

file(GLOB_RECURSE zavrsni-h5-src
        "src/zavrsni-h5/*.h"
        "src/zavrsni-h5/*.c"
)

add_library(zavrsni-h5-lib STATIC ${zavrsni-h5-src} external/font/fontOut.c)

find_package(Python3 REQUIRED COMPONENTS Interpreter Development)

target_link_directories(dsptester PRIVATE run)
target_link_libraries(dsptester PRIVATE SDL3::SDL3 winmm fftw3f-3 Python3::Python)

set(NUMPY_DIR "${Python3_SITEARCH}/numpy/_core/include")

include_directories(dsptester
        external
        external/SDL/include
        .
        ASIOSDK
        ASIOSDK/common
        ASIOSDK/host
        ASIOSDK/host/pc
        src/zavrsni-h5
        src/
        ${PYTHON_INCLUDE_DIRS}
        ${NUMPY_DIR}
)

set_target_properties(dsptester PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/run)
#set_target_properties(zavrsni-h5-lib PROPERTIES
#        LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/lib
#        ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/lib)

add_custom_command(TARGET zavrsni-h5-lib POST_BUILD
        COMMAND size ${PROJECT_SOURCE_DIR}/cmake-build-debug/libzavrsni-h5-lib.a --totals)