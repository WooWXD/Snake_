cmake_minimum_required(VERSION 3.22)
project(Snake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 優先使用系統安裝的 SFML 3；找不到（例如 Ubuntu 只有 SFML 2.x）時自動下載編譯
find_package(SFML 3 QUIET COMPONENTS Graphics Window System)
if(NOT SFML_FOUND)
    message(STATUS "System SFML 3 not found, fetching SFML 3.0.2 ...")
    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        SYSTEM)
    FetchContent_MakeAvailable(SFML)
endif()

add_executable(snake main.cpp game.cpp difficulty.cpp snake.cpp apple.cpp map.cpp)
target_link_libraries(snake PRIVATE SFML::Graphics SFML::Window SFML::System)
