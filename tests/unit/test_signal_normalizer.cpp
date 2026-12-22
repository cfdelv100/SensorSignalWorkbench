#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "core/processing/SignalNormalizer.hpp"
#include "core/models/SignalData.hpp"
#include "core/models/SignalMetadata.hpp"

#include <stdexcept>
#include <vector>
#include <algorithm>

using namespace ssaw::core::models;
using namespace ssaw::core::processing;
using namespace std;

namespace{
    SignalData createSignalData(const vector<double>& measurements){
        SignalMetadata metadata("Test Signal", "normalized units", 100.0, "TEST-001", "Normalization test");
        return SignalData(metadata, measurements);
    }
}

TEST_CASE("Normalizer scales measurements between 0 and 1"){
    SignalNormalizer normalizer;
    SignalData signal = createSignalData({10.0, 20.0, 30.0, 40.0, 50.0});
    SignalData result = normalizer.process(signal);
    auto& values = result.getMeasurements();

    REQUIRE(values.size() == 5);
    REQUIRE(values[0] == Catch::Approx(0.0));
    REQUIRE(values[1] == Catch::Approx(0.25));
    REQUIRE(values[2] == Catch::Approx(0.50));
    REQUIRE(values[3] == Catch::Approx(0.75));
    REQUIRE(values[4] == Catch::Approx(1.0));

}

TEST_CASE("Normalizer handles constant signals"){
    SignalNormalizer normalizer;
    SignalData signal = createSignalData({5.0, 5.0, 5.0, 5.0});
    SignalData result = normalizer.process(signal);

    for(double value: result.getMeasurements()){
        REQUIRE(value == Catch::Approx(0.0));
    }

}

TEST_CASE("Normalizer rejects empty signals"){
    SignalNormalizer normalizer;
    SignalData signal = createSignalData({});
    REQUIRE_THROWS_AS(normalizer.process(signal), invalid_argument);
}

TEST_CASE("Normalizer preserves original measurements"){
    SignalNormalizer normalizer;
    SignalData signal = createSignalData({10.0, 20.0, 30.0});
    SignalData result = normalizer.process(signal);

    REQUIRE(signal.getMeasurements()[0] == Catch::Approx(10.0));
    REQUIRE(signal.getMeasurements()[1] == Catch::Approx(20.0));
    REQUIRE(signal.getMeasurements()[2] == Catch::Approx(30.0));

    REQUIRE(result.getMeasurements()[0] == Catch::Approx(0.0));
    REQUIRE(result.getMeasurements()[1] == Catch::Approx(0.5));
    REQUIRE(result.getMeasurements()[2] == Catch::Approx(1.0));
}

TEST_CASE("Normalizer handles large mixed sign measurements"){
    SignalNormalizer normalizer; 
    SignalData signal = createSignalData({-1e308, 0.0, 1e308});
    SignalData result = normalizer.process(signal);
    auto& values = result.getMeasurements();

    REQUIRE(values.size() == 3);
    REQUIRE(values[0] == Catch::Approx(0.0));
    REQUIRE(values[1] == Catch::Approx(0.5));
    REQUIRE(values[2] == Catch::Approx(1.0));

}