#include "MovingAverageFilter.hpp"
#include <algorithm>
#include <stdexcept>
#include <vector>

using namespace std;

namespace ssaw::core::processing{
    MovingAverageFilter::MovingAverageFilter(const size_t windowSize):
        windowSize_(windowSize){
            if(windowSize_ == 0 || windowSize_ % 2 == 0){
                throw invalid_argument("Centered moving average require a positive odd window size.");
            }
        }
    


models::SignalData MovingAverageFilter::process(const models::SignalData& signal)const{
    auto& measurements = signal.getMeasurements();
    
    if(measurements.empty()){
        throw invalid_argument("Cannot filter an empty signal.");
    }
    vector<double> filteredMeasurements;
    filteredMeasurements.reserve(measurements.size());
    
    size_t halfWindow = windowSize_ / 2;
    for(size_t i = 0; i < measurements.size(); i++){
        size_t start = (i > halfWindow) ? i - halfWindow : 0;
        size_t end = min(measurements.size(), i + halfWindow + 1);
    
        // find largest abs value in the window.
        double scale = 0.0;
        for(size_t j = start; j < end; j++){
           scale = max(scale, abs(measurements[j]));
        }

        if(scale == 0.0){
            filteredMeasurements.push_back(0.0);
            continue;
        }

        // average scaled measurements to reduce overflow risk.
        double scaledSum = 0.0;
        for(size_t j = start; j < end; j++){
            scaledSum += measurements[j] / scale;
        }

        double average = (scaledSum / static_cast<double>(end - start)) * scale;
        filteredMeasurements.push_back(average);
    }
    return models::SignalData(signal.getMetadata(), filteredMeasurements);
}

}

