#include "DetentCounter.h"

namespace m5_redux {

void DetentCounter::begin(std::uint32_t nowMs) {
    previousCount_ = 0;
    remainder_ = 0;
    lastChangeMs_ = nowMs;
}

std::int32_t DetentCounter::update(std::int64_t count, std::uint32_t nowMs) {
    if (count != previousCount_) {
        lastChangeMs_ = nowMs;
    } else if (remainder_ != 0 && nowMs - lastChangeMs_ >= kSettleMs) {
        remainder_ = 0;  // the knob rests here, so this is a detent
    }
    remainder_ += count - previousCount_;
    previousCount_ = count;

    const std::int64_t detents = remainder_ / kCountsPerDetent;
    remainder_ -= detents * kCountsPerDetent;
    return static_cast<std::int32_t>(detents);
}

}  // namespace m5_redux
