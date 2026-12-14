cmake_minimum_required(VERSION 3.14)

# Отключаем сборку GoogleMock (как во 2-й лабе)
option(BUILD_GMOCK "Builds the googlemock subproject" OFF)
option(BUILD_SAMPLES "Builds all samples" ON)

set(PROJECT_NAME translator)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Фикс конфликта библиотек времени выполнения для Visual Studio
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

include(CTest)
enable_testing()

set(MP2_TESTS "test_${PROJECT_NAME}")
set(MP2_INCLUDES "${PROJECT_SOURCE_DIR}/include")

include_directories("${MP2_INCLUDES}")

# 1. Сборка консольного приложения (samples/main.cpp)
if(BUILD_SAMPLES)
    file(GLOB SAMPLE_SRCS "${PROJECT_SOURCE_DIR}/samples/*.cpp")
    add_executable(sample_${PROJECT_NAME} ${SAMPLE_SRCS})
endif()

# 2. Сборка тестов (test/*.cpp)
if(BUILD_TESTING)
    add_subdirectory("${PROJECT_SOURCE_DIR}/gtest/googletest-1.18.0")
    set(MP2_GTEST_INCLUDES "${gtest_SOURCE_DIR}/include/gtest")
    include_directories("${MP2_GTEST_INCLUDES}")

    file(GLOB TEST_SRCS "${PROJECT_SOURCE_DIR}/test/*.cpp")
    add_executable(${MP2_TESTS} ${TEST_SRCS})
    target_link_libraries(${MP2_TESTS} gtest)
endif()

# Отчет о конфигурации
message(STATUS "")
message(STATUS "General configuration for ${PROJECT_NAME}")
message(STATUS "======================================")
message(STATUS "")
message(STATUS "   Configuration: ${CMAKE_BUILD_TYPE}")
message(STATUS "")
