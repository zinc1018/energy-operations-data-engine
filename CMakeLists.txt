cmake_minimum_required(VERSION 3.16)

project(energy_operations_data_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_library(energy_operations
    src/controller.cpp
    src/market_io.cpp
    src/repository.cpp
    src/validator.cpp
)

target_include_directories(energy_operations
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(energy_operations_tests
    tests/test_main.cpp
)

target_link_libraries(energy_operations_tests
    PRIVATE
        energy_operations
)

target_compile_definitions(energy_operations_tests
    PRIVATE
        EODE_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

add_test(NAME energy_operations_tests COMMAND energy_operations_tests)

add_executable(energy_operations_cli
    app/main.cpp
)

target_link_libraries(energy_operations_cli
    PRIVATE
        energy_operations
)
