cmake_minimum_required(VERSION 3.16)
project(DualSleep LANGUAGES C)
include(FetchContent)

set(CMAKE_BUILD_TYPE Release) #NOTE: Set to Debug to be able to use console and debugging
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

#Fetching hidapi library
FetchContent_Declare(
    hidapi
    GIT_REPOSITORY https://github.com/libusb/hidapi.git
    GIT_TAG        master
)
option(BUILD_SHARED_LIBS OFF)
FetchContent_MakeAvailable(hidapi)

#Source files
set(SOURCES "main.c")
if(WIN32)
    list(APPEND SOURCES "${CMAKE_SOURCE_DIR}/Resources/resources.rc")
endif()

add_executable(${PROJECT_NAME} ${SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE hidapi::hidapi)

#Release/Debug properties
set_target_properties(${PROJECT_NAME} PROPERTIES 
    WIN32_EXECUTABLE $<$<CONFIG:Release>:TRUE> #Disable console in Release build
    
    OUTPUT_NAME_RELEASE "${PROJECT_NAME}"
    OUTPUT_NAME_DEBUG   "${PROJECT_NAME} (DEBUG)"
)

#Compiler flags
if(MSVC OR CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(${PROJECT_NAME} PRIVATE 
        /W4
        $<$<CONFIG:Release>:
            /Os
        >
    )

#GNU-like compilers: GCC, Clang, AppleClang
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang" AND CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
    target_compile_options(${PROJECT_NAME} PRIVATE 
        -Wall
        $<$<CONFIG:Release>:
            -Os
        >
    )
endif()