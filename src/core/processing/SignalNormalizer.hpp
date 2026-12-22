#pragma once
#include "core/interfaces/ISignalProcessor.hpp"

namespace ssaw::core::processing{
    class SignalNormalizer final : public interfaces::ISignalProcessor{
        public:
            [[nodiscard]]
            models::SignalData process(const models::SignalData& signal) const override;
    };
}
