#pragma once

#include "core/interfaces/ISignalProcessor.hpp"
#include <memory>
#include <vector>

using namespace std;

namespace ssaw::core::processing{
    class SignalProcessingPipeline{
        public:
            void addProcessor(shared_ptr<interfaces::ISignalProcessor> processor);
            [[nodiscard]]
            models::SignalData process(models::SignalData& signal) const;
        
        private:
            vector<shared_ptr<interfaces::ISignalProcessor>> processors_;

    };
}