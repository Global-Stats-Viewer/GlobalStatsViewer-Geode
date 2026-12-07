cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(GlobalStatsViewer VERSION 1.0.0)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE src)

if(NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})

option(GSV_TESTING "Enable local testing mode" ON)
if(GSV_TESTING)
    target_compile_definitions(${PROJECT_NAME} PUBLIC GSV_TESTING=1)
    set(GSV_API_BASEURL "https://api.globalstatsviewer.com/dev" CACHE STRING "" FORCE)
else()
    set(GSV_API_BASEURL "https://api.globalstatsviewer.com/v3" CACHE STRING "" FORCE)
endif()

target_compile_definitions(${PROJECT_NAME} PRIVATE GSV_API_BASEURL="${GSV_API_BASEURL}")

set(CW_WEB_BASEURL "${GSV_API_BASEURL}" CACHE STRING "" FORCE)

CPMAddPackage("gh:dankmeme01/cue#main")
CPMAddPackage("gh:Cheeseworks/rhatts-geode-sillies#main")
CPMAddPackage("gh:stephenberry/glaze@9.1.0")
target_link_libraries(${PROJECT_NAME} cue rhatt glaze::glaze)
