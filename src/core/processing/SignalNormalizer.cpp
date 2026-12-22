#include "SignalNormalizer.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

using namespace std;

namespace ssaw::core::processing{
    models::SignalData SignalNormalizer::process(const models::SignalData& signal) const{
        const auto& measurements = signal.getMeasurements();
        if(measurements.empty()){
            throw invalid_argument("Cannot normalize an empty signal.");
        }

        const auto[minimum, maximum] = minmax_element(measurements.begin(), measurements.end());
        vector<double> normalizedMeasurements;
        normalizedMeasurements.reserve(measurements.size());

        double scale = max(abs(*minimum), abs(*maximum));
        if(*minimum == *maximum){
            normalizedMeasurements.assign(measurements.size(), 0.0);
        }
        else if(*minimum < 0.0 && *maximum > 0.0){
            // scale to avoid overflow when subtracting large values with opposite signs.
            double scaledMinimum = *minimum / scale;
            double scaledMaximum = *maximum / scale;
            double scaledRange = scaledMaximum - scaledMinimum;

            for(double value: measurements){
                normalizedMeasurements.push_back(((value / scale) - scaledMinimum) / scaledRange);
            }
        }
        else{
            //same sign values have representable difference
            double range = *maximum - *minimum;
            for(double value: measurements){
                normalizedMeasurements.push_back((value - *minimum) / range);
            }
        }
        return models::SignalData(signal.getMetadata(), normalizedMeasurements);
    }
}