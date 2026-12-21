cmake_minimum_required(VERSION 3.25)
project(OR_AI_Creator_Graphic_Design_Agent VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(OR_CREATOR_BUILD_TESTS "Build the OR Creator test suite" ON)

set(OR_CREATOR_CORE_SOURCES
    src/policy.cpp
    src/mock_render_adapter.cpp
    src/agent.cpp
)

add_library(or_creator_core STATIC ${OR_CREATOR_CORE_SOURCES})
add_library(ORCreator::Core ALIAS or_creator_core)

target_include_directories(or_creator_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(or_creator_core PUBLIC cxx_std_20)
set_target_properties(or_creator_core PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

if(MSVC)
    target_compile_options(or_creator_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(or_creator_core PRIVATE
        -Wall -Wextra -Wpedantic -Wconversion -Wshadow
    )
endif()

include(CTest)
if(BUILD_TESTING AND OR_CREATOR_BUILD_TESTS)
    add_subdirectory(tests)
endif()
