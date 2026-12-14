#include <cstdint>

#include <unity.h>

#include "platform/DetentCounter.h"

namespace {

using m5_redux::DetentCounter;

// Calls update() every 10 ms from fromMs to toMs with the count unchanged, as
// the main loop does while the knob rests, and returns the steps reported.
std::int32_t restAt(DetentCounter& counter, std::int64_t count, std::uint32_t fromMs,
                    std::uint32_t toMs) {
    std::int32_t steps = 0;
    for (std::uint32_t now = fromMs; now <= toMs; now += 10) {
        steps += counter.update(count, now);
    }
    return steps;
}

void test_one_detent_is_one_step_each_way() {
    DetentCounter counter;
    counter.begin(0);

    TEST_ASSERT_EQUAL_INT32(1, counter.update(2, 10));
    TEST_ASSERT_EQUAL_INT32(-1, counter.update(0, 20));
}

void test_a_detent_split_across_passes_still_counts() {
    DetentCounter counter;
    counter.begin(0);

    TEST_ASSERT_EQUAL_INT32(0, counter.update(1, 10));
    TEST_ASSERT_EQUAL_INT32(0, restAt(counter, 1, 20, 100));
    TEST_ASSERT_EQUAL_INT32(1, counter.update(2, 110));
}

// Observed on an M5Stack Core2 remote: one encoder read a count of 1 just after
// power-on. Every turn back the other way then lost its first detent, because
// the half-detent remainder from boot absorbed half of it.
void test_a_turn_back_after_a_boot_half_count_is_not_lost() {
    DetentCounter counter;
    counter.begin(0);

    TEST_ASSERT_EQUAL_INT32(0, counter.update(1, 10));
    TEST_ASSERT_EQUAL_INT32(0, restAt(counter, 1, 20, 1000));
    TEST_ASSERT_EQUAL_INT32(-1, counter.update(-1, 1010));
}

void test_a_half_count_is_kept_while_the_knob_still_moves() {
    DetentCounter counter;
    counter.begin(0);

    TEST_ASSERT_EQUAL_INT32(0, counter.update(1, 10));
    TEST_ASSERT_EQUAL_INT32(0, restAt(counter, 1, 20, 10 + DetentCounter::kSettleMs - 10));
    TEST_ASSERT_EQUAL_INT32(1, counter.update(2, 10 + DetentCounter::kSettleMs));
}

}  // namespace

void setUp() {}

void tearDown() {}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_one_detent_is_one_step_each_way);
    RUN_TEST(test_a_detent_split_across_passes_still_counts);
    RUN_TEST(test_a_turn_back_after_a_boot_half_count_is_not_lost);
    RUN_TEST(test_a_half_count_is_kept_while_the_knob_still_moves);
    return UNITY_END();
}
