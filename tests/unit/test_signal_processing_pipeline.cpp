#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "core/models/SignalData.hpp"
#include "core/models/SignalMetadata.hpp"
#include "core/processing/SignalNormalizer.hpp"
#include "core/processing/MovingAverageFilter.hpp"
#include "core/processing/SignalProcessingPipeline.hpp"

#include <memory>
#include <stdexcept>
#include <vector>

using namespace std;

using namespace ssaw::core::models;
using namespace ssaw::core::processing;

namespace{
    SignalData createSignalData(const vector<double>& measurements){
        SignalMetadata metadata("Test Signal", "units", 100.0, "TEST-001", "Pipeline test");
        return SignalData(metadata, measurements);
    }
}

TEST_CASE("Empty pipeline returns original signal"){
    SignalProcessingPipeline pipeline;
    SignalData signal = createSignalData({1.0, 2.0, 3.0});
    SignalData result = pipeline.process(signal);

    REQUIRE(result.getMeasurements() == signal.getMeasurements());

}

TEST_CASE("Pipeline applies processors in sequence"){
    SignalProcessingPipeline pipeline;
    pipeline.addProcessor(make_shared<SignalNormalizer>());
    pipeline.addProcessor(make_shared<MovingAverageFilter>(3));

    SignalData signal = createSignalData({10.0, 20.0, 30.0, 40.0, 50.0});
    SignalData result = pipeline.process(signal);

    const auto& measurements = result.getMeasurements();

    REQUIRE(measurements.size() == 5);
    REQUIRE(measurements[0] == Catch::Approx(0.125));
    REQUIRE(measurements[1] == Catch::Approx(0.25));
    REQUIRE(measurements[2] == Catch::Approx(0.5));
    REQUIRE(measurements[3] == Catch::Approx(0.75));
    REQUIRE(measurements[4] == Catch::Approx(0.875));

}

TEST_CASE("Pipeline rejects null processors"){
    SignalProcessingPipeline pipeline;
    REQUIRE_THROWS_AS(pipeline.addProcessor(nullptr), invalid_argument);

}

TEST_CASE("Pipeline does not modify original signal"){
    SignalProcessingPipeline pipeline;
    pipeline.addProcessor(make_shared<SignalNormalizer>());

    SignalData signal= createSignalData({10.0, 20.0, 30.0});
    vector<double> original = signal.getMeasurements();
    SignalData result = pipeline.process(signal);

    REQUIRE(signal.getMeasurements() == original);
    REQUIRE(result.getMeasurements() != original);

}