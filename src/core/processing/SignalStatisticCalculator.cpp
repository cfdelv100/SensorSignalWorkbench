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
        //Increments the mean instead of summing all measurements first.
       
        const auto[minimum, maximum] = minmax_element(measurements.begin(), measurements.end());
    
        double runningMean = 0.0;

        for(size_t i = 0; i < sampleCount; i++){
            const double value = measurements[i];
            runningMean += (value - runningMean) / static_cast<double>(i + 1);
        }
        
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

        //calculate standard deviation 
        double deviationScale = 0.0;
        double deviationScaledSquares = 0.0;
        
        for(const double value: measurements){
            const double deviation = abs(value - runningMean);
            if(deviation == 0.0){
                continue;
            }
            if(deviationScale < deviation){
                const double ratio = deviationScale / deviation;
                deviationScaledSquares = 1.0 + deviationScaledSquares * ratio * ratio;
                deviationScale = deviation;
            }
            else{
                const double ratio = deviation / deviationScale;
                deviationScaledSquares += ratio * ratio;
            }
        }
        const double standardDeviation = deviationScale * sqrt(deviationScaledSquares / static_cast<double>(sampleCount));
        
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