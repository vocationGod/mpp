## 
cmake_minimum_required(VERSION 3.16)

## 
project(mpp DESCRIPTION "Media Process Platform" LANGUAGES CXX)

##
include(GNUInstallDirs)

##
set(BUILD_SHARED_LIBS ON)

##
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

##
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN TRUE)

##
option(MPP_BUILD_TEST "Build test" ON)

##
if(WIN32)
    add_compile_definitions(MPP_BUILD)
endif()

##
if(MSVC)
    add_compile_options(/utf-8)
endif()

##
add_subdirectory(src)

##
if(MPP_BUILD_TEST)
    add_subdirectory(test)
endif()