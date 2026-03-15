cmake_minimum_required(VERSION 3.22.1)

project("il2cppstuff")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(APP_SOURCES
        main.cpp
        hooks.cpp
)



add_subdirectory(imgui)
add_subdirectory(KittyMemory)

if(NOT TARGET dobby)
    set(DOBBY_DIR ${PROJECT_SOURCE_DIR}/Dobby)
    macro(SET_OPTION option value)
        set(${option} ${value} CACHE INTERNAL "" FORCE)
    endmacro()
    SET_OPTION(DOBBY_DEBUG OFF)
    SET_OPTION(DOBBY_GENERATE_SHARED OFF)
    add_subdirectory(${DOBBY_DIR} Dobby)
    get_property(DOBBY_INCLUDE_DIRECTORIES
            TARGET dobby
            PROPERTY INCLUDE_DIRECTORIES)
    include_directories(
            .
            ${DOBBY_INCLUDE_DIRECTORIES}
            $<TARGET_PROPERTY:dobby,INCLUDE_DIRECTORIES>
    )
endif()



add_library(${PROJECT_NAME} SHARED
        ${APP_SOURCES}
)



target_include_directories(${PROJECT_NAME} PRIVATE
        include
        il2cpp
})

set(SYSTEM_LIBRARIES
        android
        EGL
        GLESv3
        log
)



target_link_libraries(${PROJECT_NAME}
        KittyMemory
        dobby
        ImGui
        ${SYSTEM_LIBRARIES}
       )

