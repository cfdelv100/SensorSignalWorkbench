
cmake_minimum_required(VERSION 3.21)

project(
    SensorSignalWorkbench
    VERSION 0.1.0
    DESCRIPTION "Sensor signal analysis application"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
)

FetchContent_MakeAvailable(Catch2)

# Main application executable
add_executable(ssaw
    src/main.cpp

    src/core/models/SignalMetadata.cpp
    src/core/models/SignalData.cpp
    src/core/models/SignalStatistics.cpp

    src/core/processing/SignalStatisticCalculator.cpp
    src/core/processing/SignalNormalizer.cpp
    src/core/processing/MovingAverageFilter.cpp
    src/core/processing/SignalProcessingPipeline.cpp
)

target_include_directories(ssaw
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

# Compiler warnings
if(MSVC)
    target_compile_options(ssaw PRIVATE /W4 /permissive-)
else()
    target_compile_options(ssaw PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Testing configuration
include(CTest)

if(BUILD_TESTING)

    add_executable(ssaw_tests
        tests/unit/test_main.cpp
        test/unit/test_signal_models.cpp
        tests/unit/test_signal_statistics.cpp
        tests/unit/test_signal_normalizer.cpp
        tests/unit/test_moving_average_filter.cpp
        tests/unit/test_signal_processing_pipeline.cpp
        

        src/core/models/SignalMetadata.cpp
        src/core/models/SignalData.cpp
        src/core/models/SignalStatistics.cpp

        src/core/processing/SignalStatisticCalculator.cpp
        src/core/processing/SignalNormalizer.cpp
        src/core/processing/MovingAverageFilter.cpp
        src/core/processing/SignalProcessingPipeline.cpp
    )

    target_include_directories(ssaw_tests
        PRIVATE
            ${PROJECT_SOURCE_DIR}/src
    )

    target_link_libraries(ssaw_tests
        PRIVATE
            Catch2::Catch2WithMain
    )

    if(MSVC)
        target_compile_options(ssaw_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(ssaw_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    include(Catch)
    catch_discover_tests(ssaw_tests)

endif()
