cmake_minimum_required(VERSION 3.28)
project(PolymorphicEngine CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

set(SOURCES
        src/main.cpp
        src/MemoryProtection.cpp
        src/PolymorphicPayload.cpp
)

add_executable(PolymorphicEngine ${SOURCES})

if(WIN32)
    target_compile_definitions(PolymorphicEngine PRIVATE PLATFORM_WINDOWS)
elseif(UNIX)
    target_compile_definitions(PolymorphicEngine PRIVATE PLATFORM_LINUX)
endif()