export module counter_manager;

import counter;
import wrong_line;

import <algorithm>;
import <cstdint>;
import <iostream>;
import <memory>;
import <unordered_map>;
import <utility>;
import <vector>;
#define int64_t uint64_t
export class Counter_manager {
private:
  std::unordered_map<std::int64_t, std::unique_ptr<Counter>> data;

public:
  Counter_manager() noexcept {}

  void add_counter(std::int64_t key, std::unique_ptr<Counter> val) {
    auto [it, success] = data.try_emplace(key, std::move(val));

    if (!success)
      throw Wrong_line();
  }

  void remove_counter(std::int64_t key) {
    auto pos = data.find(key);

    if (pos == data.end())
      throw Wrong_line();

    data.erase(pos);
  }

  void print_value(std::int64_t key) const {
    auto pos = data.find(key);

    if (pos == data.end())
      throw Wrong_line();

    std::cout << "C " << key << ' ' << pos->second->get_count() << '\n';
  }

  void perform_ticks(std::int64_t value) const {
    // Stores events: key of counter, time of its report.
    std::vector<std::pair<std::int64_t, std::uint64_t>> ticks;

    for (const auto &[num, counter] : data) {
      counter->perform_ticks(
          value, [&](std::uint64_t time) { ticks.emplace_back(num, time); });
    }

    // Sort by time and then by keys.
    std::sort(ticks.begin(), ticks.end(), [](auto a, auto b) {
      if (a.second != b.second)
        return a.second < b.second;
      return a.first < b.first;
    });

    for (const auto &[num, time] : ticks) {
      std::cout << "E " << num << ' ' << time << '\n';
    }
  }
};
