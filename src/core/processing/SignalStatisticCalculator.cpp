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

        // const double sum = std::accumulate(measurements.begin(), measurements.end(), 0.0);
        // const double mean = 0.0;
        //Increments the mean instead of summing all measurements first.
       
        const auto[minimum, maximum] = minmax_element(measurements.begin(), measurements.end());
    
        double runningMean = 0.0;
        double sumSquaredDeviations = 0.0;

        for(size_t i = 0; i < sampleCount; i++){
            const double value = measurements[i];
            const double delta = value - runningMean;
            runningMean += delta / static_cast<double>(i + 1);
            const double deltaAfterUpdate = value - runningMean;
            sumSquaredDeviations += delta * deltaAfterUpdate;
        }
        
        //population standard deviation
        const double variance = sumSquaredDeviations/ static_cast<double>(sampleCount);
        const double standardDeviation = sqrt(variance);
        
        //calculate rms
        double scale = 0.0;
        double scaledSumSquares = 0.0;
        for(const double value: measurements){
            const double absoluteValue = abs(value);
            if(absoluteValue == 0.0){
                continue;
            }
            if(scale < absoluteValue){
                const double ratio = scale / absoluteValue;
                scaledSumSquares = 1.0 + scaledSumSquares * ratio * ratio;
                scale = absoluteValue;
            }
            else{
                const double ratio = absoluteValue / scale;
                scaledSumSquares += ratio * ratio;

            }
        }
        const double rms = scale * sqrt(scaledSumSquares / static_cast<double>(sampleCount));

        
        return models::SignalStatistics(
            sampleCount,
            runningMean,
            *minimum, 
            *maximum, 
            rms, 
            standardDeviation
        );


    }
}