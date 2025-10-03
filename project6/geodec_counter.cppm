export module geodec_counter;

import <algorithm>;
import <cstddef>;
import <cstdint>;
import <functional>;
import <vector>;

import counter;

export class Geodec_counter : public Counter {
private:
  static constexpr std::uint64_t max_geodec_val = 1e12 - 1;

  static constexpr std::vector<std::uint64_t> geo_gen() {
    std::uint64_t a = 9;

    std::vector<std::uint64_t> res;
    while (a <= max_geodec_val) {
      res.push_back(a);
      a = a * 10 + 9;
    }
    return res;
  }

  const static inline std::vector<std::uint64_t> geo{geo_gen()};
  std::size_t next_geo = 0; // index of next important number

  virtual void perform_inner_ticks(std::uint64_t ticks,
                                   const std::function<void(std::uint64_t)>
                                       &report_ov) noexcept override {
    std::uint64_t initial_ticks = ticks;

    while (ticks != 0) {

      std::uint64_t how_many = std::min(ticks, geo[next_geo] - inner_value);
      ticks -= how_many;
      inner_value += how_many;

      // ticks remain, and geodec number is achieved.
      if (ticks) {
        --ticks;
        inner_value = 0;
        next_geo = (next_geo + 1) % geo.size();
        report_ov(initial_ticks - ticks);
      }
    }
  }

public:
  Geodec_counter(std::uint64_t ignored2) noexcept : Counter(ignored2) {}
};