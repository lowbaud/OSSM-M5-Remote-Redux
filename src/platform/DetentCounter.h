#pragma once

#include <cstdint>

namespace m5_redux {

// Turns one encoder's raw count (two counts per detent in half-quad mode) into
// detent steps.
class DetentCounter {
  public:
    static constexpr std::int64_t kCountsPerDetent = 2;
    // A knob at rest sits on a detent, so a half-detent remainder left this
    // long is a phase error (the count at power-on, a bounced or missed edge),
    // not part of a turn. Left in place, it swallowed the first detent of
    // every turn back the other way.
    static constexpr std::uint32_t kSettleMs = 250;

    void begin(std::uint32_t nowMs);
    // Detent steps since the last call, signed by direction. Call it every
    // loop pass: the settle needs to see the count at rest.
    std::int32_t update(std::int64_t count, std::uint32_t nowMs);

  private:
    std::int64_t previousCount_ = 0;
    std::int64_t remainder_ = 0;
    std::uint32_t lastChangeMs_ = 0;
};

}  // namespace m5_redux
