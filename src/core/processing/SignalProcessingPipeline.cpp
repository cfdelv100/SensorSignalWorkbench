#include "SignalProcessingPipeline.hpp"

#include <stdexcept>
#include <utility>

using namespace std;

namespace ssaw::core::processing{

    void SignalProcessingPipeline::addProcessor(shared_ptr<interfaces::ISignalProcessor> processor){
        if(!processor){
            throw invalid_argument("Cannot add a null processor to the pipeline");

        }
        processors_.push_back(processor);
    }

    models::SignalData SignalProcessingPipeline::process(models::SignalData& signal) const{
        models::SignalData currentSignal = signal;
        for(auto& processor : processors_){
            currentSignal = processor->process(currentSignal);
        }

        return currentSignal;
    }
}