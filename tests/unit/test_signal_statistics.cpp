#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "core/models/SignalData.hpp"
#include "core/models/SignalMetadata.hpp"
#include "core/processing/SignalStatisticCalculator.hpp"

#include <cmath>
#include <vector>
#include <stdexcept>

using namespace ssaw::core::models;
using namespace ssaw::core::processing;

TEST_CASE("Calculator computes basic signal statistics", "[statistics]"){
    SignalMetadata metadata("Test Signal", "units", 100.0, "TEST-001", "Statistics test");

    SignalData signal(metadata, {1.0, 2.0, 3.0, 4.0});
    
    const auto statistics = SignalStatisticCalculator::calculate(signal);

    REQUIRE(statistics.getSampleCount() == 4);
    REQUIRE(statistics.getMean() == 2.5);
    REQUIRE(statistics.getMinimum() == 1.0);
    REQUIRE(statistics.getMaximum() == 4.0);

    REQUIRE(statistics.getRootMeanSquare() == Catch::Approx(std::sqrt(7.5)));

    REQUIRE(statistics.getStandardDeviation() == Catch::Approx(std::sqrt(1.25)));

}

TEST_CASE("Calculator rejects empty signals", "[statistics][validation]"){
    SignalMetadata metadata("Empty Signal", "units", 100.0, "TEST-002", "Empty test");

    SignalData signal(metadata, {});
    REQUIRE_THROWS_AS(SignalStatisticCalculator::calculate(signal), std::invalid_argument);
}

