#pragma once

#include "core/models/SignalData.hpp"
#include "core/models/SignalStatistics.hpp"

namespace ssaw::core::processing{
    class SignalStatisticCalculator{
        public:
            static models::SignalStatistics calculate(const models::SignalData& signal);

    };
}