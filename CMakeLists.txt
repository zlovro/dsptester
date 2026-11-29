cmake_minimum_required(VERSION 3.31)
project(dsptester)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# This assumes the SDL source is available in external/SDL
add_subdirectory(external/SDL EXCLUDE_FROM_ALL)

add_link_options(-Wl,-Map=memory.map)

# Create your game executable target as usual
add_executable(dsptester WIN32
        src/main.cpp
        src/zavrsni-h5/gfx/st7920.c
        src/zavrsni-h5/types.h
        src/zavrsni-h5/gfx/ui_control.c
        src/zavrsni-h5/gfx/ui_control.h
        src/zavrsni-h5/audiofx/effect.c
        src/zavrsni-h5/audiofx/effect.h
        src/zavrsni-h5/audiofx/effect_distorsion.c
        src/zavrsni-h5/audiofx/effect_distorsion.h
        src/zavrsni-h5/audiofx/effect_eq.c
        src/zavrsni-h5/audiofx/effect_eq.h
        src/wavstreamer.cpp
        src/wavstreamer.hpp
        src/zavrsni-h5/dsp.c
        src/zavrsni-h5/dsp.h
        src/zavrsni-h5/gfx/ui_common.h
        src/zavrsni-h5/audiofx/algo/fxalgo_xpass.c
        src/zavrsni-h5/audiofx/algo/fxalgo_xpass.h
        src/zavrsni-h5/audiofx/algo/fxalgo_fir.c
        src/zavrsni-h5/audiofx/algo/fxalgo_fir.h
        src/zavrsni-h5/audiofx/algo/fxalgo_eq.c
        src/zavrsni-h5/audiofx/algo/fxalgo_eq.h
        src/zavrsni-h5/screens/pedalboard.c
        src/zavrsni-h5/screens/pedalboard.h
        src/zavrsni-h5/audiofx/effect_noisegate.c
        src/zavrsni-h5/audiofx/effect_noisegate.h
        src/zavrsni-h5/audiofx/effect_volume.c
        src/zavrsni-h5/audiofx/effect_volume.h
        src/zavrsni-h5/audiofx/effect_chorus.c
        src/zavrsni-h5/audiofx/effect_chorus.h
        src/zavrsni-h5/audiofx/effect_delay.c
        src/zavrsni-h5/audiofx/effect_delay.h
        src/zavrsni-h5/audiofx/algo/fxalgo_noisegate.c
        src/zavrsni-h5/audiofx/algo/fxalgo_noisegate.h
        src/zavrsni-h5/audiofx/algo/fxalgo_volume.c
        src/zavrsni-h5/audiofx/algo/fxalgo_volume.h
        src/zavrsni-h5/input.c
        src/zavrsni-h5/input.h
        src/zavrsni-h5/audiofx/algo/fxalgo_ds.c
        src/zavrsni-h5/audiofx/algo/fxalgo_ds.h
        src/zavrsni-h5/iohelper.c
        src/zavrsni-h5/iohelper.h
        src/zavrsni-h5/gfx/gfx.c
        src/zavrsni-h5/gfx/gfx.h
        src/zavrsni-h5/gfx/ui_common.c
        src/zavrsni-h5/audiofx/algo/fxalgo_mrms.c
        src/zavrsni-h5/audiofx/algo/fxalgo_mrms.h
        src/zavrsni-h5/gfx/effect_common_ui.c
        src/zavrsni-h5/gfx/effect_common_ui.h
        src/emu.c
        src/emu.h
        src/zavrsni-h5/screens/tuner.c
        src/zavrsni-h5/screens/tuner.h
        src/zavrsni-h5/screens/savemgr.c
        src/zavrsni-h5/screens/savemgr.h
        src/zavrsni-h5/screens/textedit.c
        src/zavrsni-h5/screens/textedit.h
)

file(GLOB_RECURSE zavrsni-h5-src
        "src/zavrsni-h5/*.h"
        "src/zavrsni-h5/*.c"
)

add_library(zavrsni-h5-lib STATIC ${zavrsni-h5-src})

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
set_target_properties(zavrsni-h5-lib PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/lib
        ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/lib)

add_custom_command(TARGET zavrsni-h5-lib POST_BUILD
        COMMAND size ${PROJECT_SOURCE_DIR}/lib/libzavrsni-h5-lib.a --totals)