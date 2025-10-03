export module counter;

import <algorithm>;
import <cstdint>;
import <functional>;

export class Counter {
protected:
  std::uint64_t inner_value = 0;

private:
  std::uint64_t max_ignore;

  std::uint64_t wait_for_tick;
    // after max_ignore - wait_for_tick ticks, next one will not be ignored.

  virtual void
  perform_inner_ticks(std::uint64_t,
                      const std::function<void(std::uint64_t)> &) noexcept = 0;

public:
  Counter(std::uint64_t ignore2) noexcept
      : max_ignore{ignore2}, wait_for_tick{max_ignore} {}

  void perform_ticks(std::uint64_t value, auto call_tick) noexcept {

    std::uint64_t time_since_previous_operation = 0;

    { // make sure wait_for_tick = 0 - next tick will not be ignored.
      std::uint64_t tmp = std::min(max_ignore - wait_for_tick, value);
      wait_for_tick += tmp;
      time_since_previous_operation = tmp;
      value -= tmp;

      if (value == 0)
        return; // not a single tick will happen.
    }

    // Number of cycles: real tick, ignored ticks....
    std::uint64_t repeated_ticks =
        (max_ignore != UINT64_MAX) ? (value / (max_ignore + 1)) : 0;
    value -= repeated_ticks * (max_ignore + 1);

    if (value) {
      wait_for_tick = value - 1;
      ++repeated_ticks;
    }

    perform_inner_ticks(repeated_ticks, [&](std::uint64_t counted) {
      call_tick(time_since_previous_operation + 1 +
                (counted - 1) * (max_ignore + 1));
    });
  }

  std::uint64_t get_count() const noexcept { return inner_value; }

  virtual ~Counter() {}
};