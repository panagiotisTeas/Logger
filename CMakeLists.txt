cmake_minimum_required(VERSION 3.22)
project(Logger
    VERSION 1.0.0
    LANGUAGES C
)

# C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Generate compile_commands.json for vscode intellisense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose build type" FORCE)
endif()

# Sanitizer options
option(ENABLE_ASAN "Address Sanitizer" OFF)
option(ENABLE_TSAN "Thread Sanitizer" OFF)
option(ENABLE_MSAN "Memory Sanitizer" OFF)

# Check for mutually exclusive sanitizers
if(ENABLE_ASAN AND ENABLE_TSAN)
    message(FATAL_ERROR "Address Sanitizer and Thread Sanitizer cannot be enabled simultaneously")
endif()

if(ENABLE_ASAN AND ENABLE_MSAN)
    message(FATAL_ERROR "Address Sanitizer and Memory Sanitizer cannot be enabled simultaneously")
endif()

if(ENABLE_TSAN AND ENABLE_MSAN)
    message(FATAL_ERROR "Thread Sanitizer and Memory Sanitizer cannot be enabled simultaneously")
endif()

# Apply sanitizers
if(ENABLE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

if(ENABLE_TSAN)
    add_compile_options(-fsanitize=thread)
    add_link_options(-fsanitize=thread)
endif()

if(ENABLE_MSAN)
    add_compile_options(-fsanitize=memory -fPIE -fno-omit-frame-pointer)
    add_link_options(-fsanitize=memory -pie)
endif()

# Logger library
add_library(loggerlib src/logger.c)
target_include_directories(loggerlib PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(loggerlib PRIVATE -Wall -Wextra -pedantic)

# Build Examples
option(BUILD_EXAMPLES "Examples" ON)

if(BUILD_EXAMPLES)
    # Basic Usage Example
    add_executable(basic_usage examples/basic_usage.c)
    target_include_directories(basic_usage PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(basic_usage PRIVATE loggerlib)
    target_compile_options(basic_usage PRIVATE -Wall -Wextra -pedantic)
endif()

# Get compiler and linker options
get_target_property(LOGGER_LIB_COMPILE_OPTIONS loggerlib COMPILE_OPTIONS)
get_target_property(LOGGER_LIB_LINK_OPTIONS loggerlib LINK_OPTIONS)

# Summary
message(STATUS "")
message(STATUS "=======================================================")
message(STATUS "Build:                              ${CMAKE_BUILD_TYPE}")

message(STATUS "C compiler:                         ${CMAKE_C_COMPILER}")
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
message(STATUS "C Debug flags:                      ${CMAKE_C_FLAGS_DEBUG}")
else()
message(STATUS "C Release flags:                    ${CMAKE_C_FLAGS_RELEASE}")
endif()

message(STATUS "Logger library compile options:     ${LOGGER_LIB_COMPILE_OPTIONS}")
message(STATUS "Logger library link options:        ${LOGGER_LIB_LINK_OPTIONS}")

message(STATUS "Generator:                          ${CMAKE_GENERATOR}")

message(STATUS "Build Examples:                     ${BUILD_EXAMPLES}")

message(STATUS "Enable Address Sanitizer:           ${ENABLE_ASAN}")
message(STATUS "Enable Thread Sanitizer:            ${ENABLE_TSAN}")
message(STATUS "Enable Memory Sanitizer:            ${ENABLE_MSAN}")
message(STATUS "=======================================================")
message(STATUS "")