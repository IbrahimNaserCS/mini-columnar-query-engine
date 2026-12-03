cmake_minimum_required(VERSION 3.20)

project(mini_query_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compile the storage and query engine implementations into a library.
add_library(storage
    src/storage.cpp
    src/csv_loader.cpp
    src/query.cpp
    src/batch.cpp
)

# Allow files to include "storage.hpp".
target_include_directories(storage PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Build our main executable.
add_executable(mini_query_engine
    src/main.cpp
)

# Link the storage library into the executable.
target_link_libraries(mini_query_engine PRIVATE storage)

add_executable(benchmark
    benchmarks/benchmark.cpp
    benchmarks/data_generator.hpp
)

target_link_libraries(benchmark PRIVATE storage)

enable_testing()

add_executable(storage_tests
    tests/storage_test.cpp
)

target_link_libraries(storage_tests PRIVATE storage)

add_test(NAME StorageTests COMMAND storage_tests)

add_executable(query_tests
    tests/query_test.cpp
)

target_link_libraries(query_tests PRIVATE storage)

add_test(NAME QueryTests COMMAND query_tests)

add_executable(vectorized_query_tests
    tests/vectorized_query_test.cpp
)

target_link_libraries(vectorized_query_tests PRIVATE storage)

add_test(NAME VectorizedQueryTests COMMAND vectorized_query_tests)

add_executable(batch_tests
    tests/batch_test.cpp
)

target_link_libraries(batch_tests PRIVATE storage)

add_test(NAME BatchTests COMMAND batch_tests)

add_executable(csv_loader_tests
    tests/csv_loader_test.cpp
)

target_link_libraries(csv_loader_tests PRIVATE storage)

add_test(NAME CsvLoaderTests COMMAND csv_loader_tests
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
