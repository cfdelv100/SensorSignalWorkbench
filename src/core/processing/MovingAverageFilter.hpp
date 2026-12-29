#pragma once

#include "core/interfaces/ISignalProcessor.hpp"
#include <cstddef>

using namespace std;

namespace ssaw::core::processing{
    class MovingAverageFilter final: public interfaces:: ISignalProcessor{
        public:
            explicit MovingAverageFilter(size_t windowSize);

            [[nodiscard]]
            models::SignalData process(const models::SignalData& signal) const override;
        
        private: 
            size_t windowSize_;

    };
} //namespace ssaw::core::processing