#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "core/models/SignalData.hpp"
#include "core/models/SignalMetadata.hpp"
#include "core/processing/MovingAverageFilter.hpp"

#include <cmath>
#include <vector>
#include <stdexcept>

using namespace std;

using namespace ssaw::core::models;
using namespace ssaw::core::processing;

namespace{
    SignalData createSignalData(const std::vector<double>& measurements){
       SignalMetadata metadata("Test Signal", "units", 100.0, "TEST-001", "Windows test");
       return SignalData(metadata, measurements);
    }

}

TEST_CASE("Moving average uses centered windows with symmetric boundaries"){
    MovingAverageFilter filter(3);
    SignalData signal = createSignalData({1.0, 2.0, 3.0, 4.0, 5.0});
    SignalData result = filter.process(signal);

    auto& values = result.getMeasurements();
    REQUIRE(values.size() == 5);
    REQUIRE(values[0] == Catch::Approx(1.5));
    REQUIRE(values[1] == Catch::Approx(2.0));
    REQUIRE(values[2] == Catch::Approx(3.0));
    REQUIRE(values[3] == Catch::Approx(4.0));
    REQUIRE(values[4] == Catch::Approx(4.5));

}

TEST_CASE("Moving average rejects invalid window sizes"){
    REQUIRE_THROWS_AS(MovingAverageFilter(0), invalid_argument);
    REQUIRE_THROWS_AS(MovingAverageFilter(4), invalid_argument);

}

TEST_CASE("Moving average handles large measurements"){
    MovingAverageFilter filter(3);
    SignalData signal = createSignalData({1e200, 1e200, 1e200});
    SignalData result = filter.process(signal);

    for (double value : result.getMeasurements()){
        REQUIRE(value == Catch::Approx(1e200));
    }
}