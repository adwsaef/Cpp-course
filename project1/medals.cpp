#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

using weights_t = uint32_t;
using medalscnt_t = uint32_t;
using scores_t = uint64_t;
constexpr std::size_t medal_types = 4; // no medal, gold, silver, bronze

void process_error(const medalscnt_t &line_number) {
  std::cerr << "ERROR " << line_number << '\n';
}

void add(std::unordered_map<std::string, medalscnt_t> &medals,
         const std::string &cr) {
  ++medals[cr];
}

void remove(std::unordered_map<std::string, medalscnt_t> &medals,
            const std::string &cr, const medalscnt_t &line_number) {

  // Check if medal exists, without adding information about country.
  if (!medals.contains(cr.substr(1, cr.size() - 1)) ||
      medals[cr.substr(1, cr.size() - 1)] == 0) {

    // Deletion of not existing medal.
    process_error(line_number);
  } else {

    // Take medal, without forgetting information about country.
    --medals[cr.substr(1, cr.size() - 1)];
  }
}

void print(const std::unordered_map<std::string, medalscnt_t> &medals,
           const std::string &cr) {

  // Extract scores, for each medal and save them in points.
  std::stringstream data{cr.substr(1, cr.size() - 1)};
  weights_t points[medal_types];
  points[0] = 0;
  for (std::size_t i = 1; i < medal_types; ++i)
    data >> points[i];

  // Counts score of each country and save them in res.
  std::unordered_map<std::string, scores_t> counter;
  for (const auto &[medal, count] : medals)
    counter[medal.substr(0, medal.size() - 2)] +=
        (scores_t)points[medal.back() - '0'] * count;

  std::vector<std::pair<scores_t, std::string>> res;
  for (const auto &country : counter)
    res.emplace_back(country.second, country.first);

  // Sort res in order it will be written, by scores and names lexicographicly.
  std::sort(res.begin(), res.end(), [](auto val1, auto val2) {
    if (val1.first != val2.first)
      return val1.first > val2.first;
    return val1.second < val2.second;
  });

  // Prints sorted res array, counting correct places.
  medalscnt_t current_place = 1, eq_aequo = 0;
  for (std::size_t i = 0; i < res.size(); ++i) {
    if (i != 0 && res[i].first != res[i - 1].first) {
      current_place += eq_aequo;
      eq_aequo = 1;
    } else {
      ++eq_aequo;
    }
    std::cout << current_place << ". " << res[i].second << '\n';
  }
}

} // namespace

int main() {

  // Correct input lines types.
  const std::regex new_medal("[A-Z][a-zA-Z ]*[a-zA-Z] [0-3]");
  const std::regex remove_medal("-[A-Z][a-zA-Z ]*[a-zA-Z] [1-3]");
  const std::regex print_scores(
      "=[1-9][0-9]{0,5} [1-9][0-9]{0,5} [1-9][0-9]{0,5}");

  std::string cr;
  std::unordered_map<std::string, medalscnt_t> medals;
  medalscnt_t line_number = 0;
  while (std::getline(std::cin, cr)) {
    ++line_number;

    if (std::regex_match(cr.begin(), cr.end(), new_medal)) {
      add(medals, cr);
      continue;
    }

    if (std::regex_match(cr.begin(), cr.end(), remove_medal)) {
      remove(medals, cr, line_number);
      continue;
    }

    if (std::regex_match(cr.begin(), cr.end(), print_scores)) {
      print(medals, cr);
      continue;
    }

    // Current line doesn't fit any pattern.
    process_error(line_number);
  }
}