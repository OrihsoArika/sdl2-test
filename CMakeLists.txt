cmake_minimum_required(VERSION 3.10)
project(ImGUISDL2Render VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SRC_DIR "src")
set(MATHFU_DIR "${SRC_DIR}/mathfu")
set(IMGUI_DIR "${SRC_DIR}/imgui")
set(IMGUI_BACKENDS_DIR "${IMGUI_DIR}/backends")

set(mathfu_build_benchmarks OFF CACHE BOOL "")
set(mathfu_build_tests OFF CACHE BOOL "")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL2 REQUIRED)

file(GLOB PROJECT_SOURCES "${SRC_DIR}/*.cpp")

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_BACKENDS_DIR}/imgui_impl_sdl2.cpp
    ${IMGUI_BACKENDS_DIR}/imgui_impl_sdlrenderer2.cpp
)

add_subdirectory(mathfu)

set(ALL_SOURCES ${PROJECT_SOURCES} ${IMGUI_SOURCES})

add_executable(sdl2_render ${ALL_SOURCES})

target_include_directories(sdl2_render PRIVATE
    ${IMGUI_DIR}
    ${IMGUI_BACKENDS_DIR}
    ${SRC_DIR}
    ${SDL2_INCLUDE_DIRS}
    ${MATHFU_DIR}/include 
    ${MATHFU_DIR}/dependencies/vectorial/include
)

target_link_libraries(sdl2_render PRIVATE
    SDL2::SDL2
)

set_target_properties(sdl2_render PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "bin"
    ARCHIVE_OUTPUT_DIRECTORY "lib"
    LIBRARY_OUTPUT_DIRECTORY "lib"
)
