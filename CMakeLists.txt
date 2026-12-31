cmake_minimum_required(VERSION 4.0)

# CMake 4.3+ UUID for experimental 'import std;' support
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "451f2fe2-a8a2-47c3-bc32-94786d8fc91b")

# Keep C++23 at project() time so CMake's compiler probe and import std succeed
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project("Tachyon" LANGUAGES CXX)

include(FetchContent) 

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  benchmark
  GIT_REPOSITORY https://github.com/google/benchmark
  GIT_TAG        v1.9.1
)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.7.1
)
FetchContent_Declare(
  Glaze
  GIT_REPOSITORY https://github.com/stephenberry/glaze
  GIT_TAG        v9.1.0
)

FetchContent_Declare(
    cli11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11/
    GIT_TAG v2.7.2
)

FetchContent_MakeAvailable(benchmark Catch2 Glaze cli11)

# Gather all sources and modules automatically
file(GLOB_RECURSE SRC_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
list(FILTER SRC_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
file(GLOB_RECURSE SRC_MODULES CONFIGURE_DEPENDS "src/*.ixx")

file(GLOB_RECURSE TOOL_SOURCES CONFIGURE_DEPENDS "tools/*.cpp")
file(GLOB_RECURSE TOOL_MODULES CONFIGURE_DEPENDS "tools/*.ixx")
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "test/*.cpp")
file(GLOB_RECURSE TEST_MODULES CONFIGURE_DEPENDS "test/*.ixx")
file(GLOB_RECURSE BENCH_SOURCES CONFIGURE_DEPENDS "bench/*.cpp")
file(GLOB_RECURSE BENCH_MODULES CONFIGURE_DEPENDS "bench/*.ixx")

# Shared core library (compiles src and tools once, exposes C++ modules)
add_library(TachyonCore STATIC ${SRC_SOURCES} ${TOOL_SOURCES})

set(ALL_CORE_MODULES ${SRC_MODULES} ${TOOL_MODULES}) 
if(ALL_CORE_MODULES)
    target_sources(TachyonCore PUBLIC FILE_SET CXX_MODULES FILES ${ALL_CORE_MODULES})
endif()
target_link_libraries(TachyonCore PUBLIC winhttp ws2_32 glaze::glaze CLI11::CLI11)

# Main executable (inherits Model and tool modules from TachyonCore)
add_executable(Tachyon "src/main.cpp")
target_link_libraries(Tachyon PRIVATE TachyonCore)
set_property(TARGET Tachyon PROPERTY COMPILE_WARNING_AS_ERROR ON)

# Benchmarks
add_executable(TachyonBenchMark ${BENCH_SOURCES})
set_property(TARGET TachyonBenchMark PROPERTY COMPILE_WARNING_AS_ERROR ON)
if(BENCH_MODULES)
    target_sources(TachyonBenchMark PRIVATE FILE_SET CXX_MODULES FILES ${BENCH_MODULES})
endif()
target_link_libraries(TachyonBenchMark PRIVATE TachyonCore benchmark::benchmark_main)

# Tests
add_executable(TachyonTests ${TEST_SOURCES})
set_property(TARGET TachyonTests PROPERTY COMPILE_WARNING_AS_ERROR ON)

if(TEST_MODULES)
    target_sources(TachyonTests PRIVATE FILE_SET CXX_MODULES FILES ${TEST_MODULES})
endif()
target_link_libraries(TachyonTests PRIVATE TachyonCore Catch2::Catch2WithMain)


# Custom run commands
foreach(TARGET_NAME Tachyon TachyonTests TachyonBenchMark)
    add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${TARGET_NAME}>/tools/tick_convertor"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/tick_convertor/order.tick"
            "$<TARGET_FILE_DIR:${TARGET_NAME}>/tools/tick_convertor/order.tick"
        COMMENT "Copying orders.tick for ${TARGET_NAME}..."
    )
endforeach()

set(TACHYON_MODE "all" CACHE STRING "Default run mode (static, live, all)")

add_custom_target(run-app
    COMMAND Tachyon --mode ${TACHYON_MODE}
    DEPENDS Tachyon
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running Tachyon --mode ${TACHYON_MODE}..."
)

add_custom_target(run-tests 
    COMMAND TachyonTests
    DEPENDS TachyonTests
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running Catch2 tests..."
)
 
add_custom_target(run-benchmark
    COMMAND $<TARGET_FILE:TachyonBenchMark>
    DEPENDS TachyonBenchMark
    WORKING_DIRECTORY $<TARGET_FILE_DIR:TachyonBenchMark>
    COMMENT "Running Google Benchmarks..."
)