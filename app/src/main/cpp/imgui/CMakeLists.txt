cmake_minimum_required(VERSION 3.22.1)


project(ImGui)

file(GLOB IMGUI_SOURCES
        *.cpp
)

add_library(${PROJECT_NAME} STATIC
        ${IMGUI_SOURCES}
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
        IMGUI_IMPL_OPENGL_ES3
)

target_include_directories(${PROJECT_NAME} INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
