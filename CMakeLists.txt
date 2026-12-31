cmake_minimum_required(VERSION 3.16)
project(mapper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui)

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

set(APP_SOURCES
    src/main.cpp
    src/geometry.cpp
    src/input.cpp
    src/render.cpp
    src/ui.cpp
    src/file_dialog.cpp
    src/sdl_utils.cpp
)

add_executable(mapper
    ${APP_SOURCES}
    ${IMGUI_SOURCES}
)

target_include_directories(mapper PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(mapper PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
)