export module safe_read;

import <algorithm>;
import <array>;
import <charconv>;
import <cstdint>;
import <string>;

import wrong_line; 

// Function that converts string to std::int64_t.
export std::uint64_t read_int64_t(const std::string &str) {
  // From chars ignores leading zeros.
  if (str[0] == '0' and str.size() != 1)
  throw Wrong_line(); // Leading zeros.

  std::uint64_t res;
  auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), res);

  if (ec == std::errc() && ptr == str.data() + str.size())
    return res;

  throw Wrong_line();
}

// Function that reads n std::uint64_t divided by one space, returns array of
// it.
export template <std::size_t n>
std::array<std::uint64_t, n> read_data(const std::string &data) {

  // Numbers are divided by one spaces each.
  std::size_t blanks = std::count(data.begin(), data.end(), ' ');
  if (blanks != n - 1)
    throw Wrong_line();

  std::array<std::uint64_t, n> res;
  std::size_t current_int = 0, prev_position = 0, current_position = 0;
  while (current_position <= data.size()) {
    if (current_position == data.size() or data[current_position] == ' ') {

      res[current_int++] = read_int64_t(
          data.substr(prev_position, current_position - prev_position));

      prev_position = current_position + 1;
    }

    ++current_position;
  }

  return res;
}
