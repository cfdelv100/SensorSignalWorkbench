#include "SignalStatisticCalculator.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

using namespace std;

namespace ssaw::core::processing{
    models::SignalStatistics SignalStatisticCalculator::calculate(const models::SignalData& signal){
        const auto& measurements = signal.getMeasurements();
        if(measurements.empty()){
            throw invalid_argument("Cannot calculate statistics for an empty signal.");
        }

        const size_t sampleCount = measurements.size();    

        const double sum = accumulate(measurements.begin(), measurements.end(), 0.0);
        const double mean = sum / static_cast<double>(sampleCount);
        const auto[minimum, maximum] = minmax_element(measurements.begin(), measurements.end());
        
        double squaredSum = 0.0;
        double squareDeviationSum = 0.0;

        for(const double value: measurements){
            squaredSum += value * value;
            const double deviation = value - mean;
            squareDeviationSum += deviation * deviation;
        }

        const double rms = sqrt(squaredSum / static_cast<double>(sampleCount));
        
        //population standard deviation
        const double variance = squareDeviationSum / static_cast<double>(sampleCount);

        const double standardDeviation = sqrt(variance);
        
        return models::SignalStatistics(
            sampleCount,
            mean,
            *minimum, 
            *maximum, 
            rms, 
            standardDeviation
        );


    }
}