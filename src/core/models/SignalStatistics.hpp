#pragma once
#include <cstddef>
using namespace std;

namespace ssaw::core::models{
    class SignalStatistics{
        public:
            SignalStatistics(
                size_t sampleCount,
                double mean,
                double minimum, 
                double maximum, 
                double rootMeanSquare,
                double standardDeviation
            );
            
            size_t getSampleCount() const;
            double getMean() const;
            double getMinimum() const;
            double getMaximum() const;
            double getRootMeanSquare() const;
            double getStandardDeviation() const;

        private:
            size_t sampleCount_;
            double mean_;
            double minimum_;
            double maximum_;
            double rootMeanSquare_;
            double standardDeviation_;
    };
}