#ifndef FUNCLIST_H
#define FUNCLIST_H

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace flist {

namespace detail {

// Helper function used to detect reference wrapper.
template <typename T> constexpr bool is_reference_wrapper(const T &) {
  return false;
};

template <typename T>
constexpr bool is_reference_wrapper(const std::reference_wrapper<T> &) {
  return true;
};

// Creates list from variadic template.
const inline auto create_from_not_empty = [](this const auto &self, auto arg1,
                                             auto... rest_args) {
  return [=](auto fun, auto accumulator) -> decltype(accumulator) {
    if constexpr (sizeof...(rest_args) != 0) {
      return fun(arg1, self(rest_args...)(fun, accumulator));
    } else {
      return fun(arg1, accumulator);
    }
  };
};

}; // namespace detail

const inline auto empty = [](auto, auto accumulator) -> decltype(accumulator) {
  return accumulator;
};

// Adds element before begin of list l.
const inline auto cons = [](auto element, auto list) {
  return [=](auto fun, auto accumulator) -> decltype(accumulator) {
    return fun(element, list(fun, accumulator));
  };
};

const inline auto create = [](auto... args) {
  if constexpr (sizeof...(args) == 0) {
    return empty;
  } else {
    return detail::create_from_not_empty(args...);
  }
};

// Reverses list.
const inline auto rev = [](auto list) {
  return [=](auto fun, auto accumulator) -> decltype(accumulator) {
    // Specification of empty_list which later forces correct type of
    // l(push_back, empty_spec)
    std::function<decltype(accumulator)(decltype(fun), decltype(accumulator))>
        empty_spec = empty;

    // Lambda called with this function, returns reversed version of it.
    auto type_safe_push_back =
        [](auto current_el,
           decltype(empty_spec) list2) -> decltype(empty_spec) {
      return [=](decltype(fun) fun2,
                 decltype(accumulator) accumulator2) -> decltype(accumulator) {
        return list2(fun2, fun2(current_el, accumulator2));
      };
    };

    return list(type_safe_push_back, empty_spec)(fun, accumulator);
  };
};

// Creates list, when r is range or ref_wrapper of range.
const inline auto of_range = [](auto range) {
  return [=](auto fun, auto accumulator) -> decltype(accumulator) {
    // Creates a list from a range of iterators.
    auto solve_iter = [&](this const auto &self, auto begin,
                          auto end) -> decltype(accumulator) {
      if (begin == end)
        return accumulator;
      return fun(*begin, self(std::next(begin), end));
    };

    if constexpr (detail::is_reference_wrapper(range)) {
      return solve_iter(std::ranges::begin(range.get()),
                        std::ranges::end(range.get()));
    } else {
      return solve_iter(std::ranges::begin(range), std::ranges::end(range));
    }
  };
};

// Concatenates list1 and list2.
const inline auto concat = [](auto list1, auto list2) {
  return [=](auto fun, auto accumulator) -> decltype(accumulator) {
    return list1(fun, list2(fun, accumulator));
  };
};

// Exchanges every element x of list to m(x).
const inline auto map = [](auto transformator, auto list) {
  return [=](auto fun, auto accumulator) -> decltype(accumulator) {
    return list(
        [&](auto arg1, decltype(accumulator) arg2) -> decltype(accumulator) {
          return fun(transformator(arg1), arg2);
        },
        accumulator);
  };
};

const inline auto flatten = [](auto list) {
  return [=](auto fun, auto accumulator) -> decltype(accumulator) {
    return list(
        [&](auto arg1, decltype(accumulator) arg2) -> decltype(accumulator) {
          return arg1(fun, arg2);
        },
        accumulator);
  };
};

// Erases from list, every x where p(x) == false.
const inline auto filter = [](auto my_filter, auto list) {
  return [=](auto fun, auto accumulator) -> decltype(accumulator) {
    return list(
        [&](auto arg1, decltype(accumulator) arg2) -> decltype(accumulator) {
          if (my_filter(arg1)) {
            return fun(arg1, arg2);
          } else {
            return arg2;
          }
        },
        accumulator);
  };
};

const inline auto as_string = [](const auto &list) -> std::string {
  // For optimization store all strings in vector firstly (avoid calling slow
  // rev).
  std::vector<std::string> data;
  list(
      [&data](auto first, bool) -> bool {
        std::stringstream buf1;
        buf1 << first;
        data.push_back(buf1.str());
        return false;
      },
      false);

  if (data.empty())
    return std::string("[]");

  std::reverse(data.begin(), data.end());
  // Count length of result string (+1 is for ';', '[', ']')
  // to use reserve later.
  std::size_t result_length = 1;
  for (const auto &a : data)
    result_length += a.size() + 1;

  std::string result;
  result.reserve(result_length);
  result += '[';

  for (auto &a : data)
    result += std::move(a) + ';';
  result.back() = ']';
  return result;
};

}; // namespace flist

#endif