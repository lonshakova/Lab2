cmake_minimum_required(VERSION 3.14)
project(Dynamic_Array LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем GoogleTest через FetchContent
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Включаем поддержку тестов
enable_testing()

# Создаём тестовый исполняемый файл
add_executable(Dynamic_Array_tests
    tests.cpp
    Dynamic_Array.h
)

target_link_libraries(Dynamic_Array_tests
    GTest::gtest_main
)

# Регистрируем тесты для CTest
include(GoogleTest)
gtest_discover_tests(Dynamic_Array_tests)
