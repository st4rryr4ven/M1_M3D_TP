cmake_minimum_required(VERSION 3.10)
project(M3D_ISICG CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)
find_package(assimp REQUIRED)
find_package(OpenGL REQUIRED)

# Code du projet
file(GLOB_RECURSE APP_SRC "src/*.cpp")

# gl3w
file(GLOB_RECURSE GL3W_SRC "lib/gl3w/*.c")

# Dear ImGui + backends SDL / OpenGL3
set(IMGUI_SRC
    lib/imgui/imgui.cpp
    lib/imgui/imgui_draw.cpp
    lib/imgui/imgui_tables.cpp
    lib/imgui/imgui_widgets.cpp
    lib/imgui/backends/imgui_impl_opengl3.cpp
    lib/imgui/backends/imgui_impl_sdl.cpp)

add_executable(M3D_ISICG ${APP_SRC} ${GL3W_SRC} ${IMGUI_SRC})

target_include_directories(M3D_ISICG PRIVATE
    src
    src/lab_works
    lib
    lib/gl3w
    lib/glm
    lib/stb
    lib/imgui
    lib/imgui/backends)

target_link_libraries(M3D_ISICG PRIVATE
    SDL2::SDL2 assimp::assimp OpenGL::GL ${CMAKE_DL_LIBS})
