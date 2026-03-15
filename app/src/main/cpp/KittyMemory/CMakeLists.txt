cmake_minimum_required(VERSION 3.22.1)

project(KittyMemory)

file(GLOB KITTYMEMORY_SRC *.cpp)
set(KEYSTONE_LIB ${CMAKE_CURRENT_SOURCE_DIR}/Deps/Keystone/libs-android/${CMAKE_ANDROID_ARCH_ABI}/libkeystone.a)


set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS} -Wno-unused-command-line-argument -O0 -g -std=c++20 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS} -Wno-unused-command-line-argument -O2 -s -std=c++20 -DNDEBUG")


add_library(${PROJECT_NAME} STATIC ${KITTYMEMORY_SRC})

target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(${PROJECT_NAME} -llog ${KEYSTONE_LIB})