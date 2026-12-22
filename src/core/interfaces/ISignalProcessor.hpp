#pragma once

#include "core/models/SignalData.hpp"

namespace ssaw::core::interfaces{
/*
Process implementation and revieve an existing signalData Object and return processed object without input modification.
*/
class ISignalProcessor{
    public:
        virtual ~ISignalProcessor() = default;

        /*
        @brief for processing a signal
        @param signal input data
        @return processed signal data
        */
        [[nodiscard]]
        virtual models:: SignalData process(const models::SignalData& signal) const = 0;
};

}//namespace ssaw::core::interfaces