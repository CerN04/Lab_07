cmake_minimum_required(VERSION 3.10)
project(Lab_07)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

include_directories(include)

set(SOURCES_LIB
    src/NPC.cpp
    src/Squirrel.cpp
    src/Elf.cpp
    src/Bandit.cpp
    src/factory.cpp
    src/battlefield.cpp
    src/battle_visitor.cpp
    src/observers.cpp
)

set(HEADERS
    include/NPC.hpp
    include/Squirrel.hpp
    include/Elf.hpp
    include/Bandit.hpp
    include/factory.hpp
    include/battlefield.hpp
    include/battle_visitor.hpp
    include/observers.hpp
    include/common_visitor.hpp
)

add_library(${PROJECT_NAME}_lib STATIC ${HEADERS} ${SOURCES_LIB})
target_link_libraries(${PROJECT_NAME}_lib PRIVATE Threads::Threads)

add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_lib Threads::Threads)

enable_testing()
add_executable(tests tests/test.cpp)
target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(GTest_FOUND)
    target_link_libraries(tests PRIVATE ${PROJECT_NAME}_lib GTest::gtest GTest::gtest_main Threads::Threads)
else()
    target_link_libraries(tests PRIVATE ${PROJECT_NAME}_lib gtest gtest_main Threads::Threads)
endif()
add_test(NAME MyProjectTests COMMAND tests)