#include "SignalStatistics.hpp"
using namespace std;

namespace ssaw::core::models{
    SignalStatistics::SignalStatistics(
        size_t sampleCount,
        double mean,
        double minimum,
        double maximum,
        double rootMeanSquare,
        double standardDeviation
    )
    :  sampleCount_(sampleCount),
       mean_(mean),
       minimum_(minimum),
       maximum_(maximum),
       rootMeanSquare_(rootMeanSquare),
       standardDeviation_(standardDeviation)
    {

    }

    size_t SignalStatistics::getSampleCount() const{
        return sampleCount_;
    }

    double SignalStatistics::getMean() const{
        return mean_;
    }
    double SignalStatistics::getMinimum() const{
        return minimum_;
    }
    double SignalStatistics::getMaximum() const{
        return maximum_;
    }
    double SignalStatistics::getRootMeanSquare() const{
        return rootMeanSquare_;
    }
    double SignalStatistics::getStandardDeviation() const{
        return standardDeviation_;
    }
} 