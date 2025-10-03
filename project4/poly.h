#ifndef POLY_H
#define POLY_H

#include <algorithm>
#include <array>
#include <concepts>
#include <cstdint>
#include <tuple>
#include <type_traits>
#include <utility>

template <typename T, std::size_t N> class poly;

namespace detail {

// Helper structure used to diffrentiate polynomial and not polynomial.
template <typename T> struct is_poly : std::false_type {};

template <typename T, std::size_t N>
struct is_poly<poly<T, N>> : std::true_type {};

template <typename T>
concept polynomial = is_poly<T>::value;

// Gets value of variable at args, if variable is not poly, return value, else
// use .at().
template <typename T, typename... arg>
constexpr auto get_value(const T &variable, const arg &...args) {
  if constexpr (polynomial<T>) {
    return variable.at(args...);
  } else {
    return variable;
  }
}

// T is not poly, T2 is poly
// replaces T2 inner type with std::common_type of it and T.
template <typename T, typename T2> struct replace_nested_type;

template <typename T, typename T2, std::size_t N2>
  requires(!polynomial<T> && polynomial<T2>)
struct replace_nested_type<T, poly<T2, N2>> {
  using type = poly<typename replace_nested_type<T, T2>::type, N2>;
};

template <typename T, typename T2, std::size_t N2>
  requires(!polynomial<T> && !polynomial<T2>)
struct replace_nested_type<T, poly<T2, N2>> {
  using type = poly<std::common_type_t<T, T2>, N2>;
};

template <std::size_t Res_length, typename fun>
  requires(Res_length > 1)
constexpr auto initialize(const fun &extract) {

  constexpr auto helper = std::make_index_sequence<Res_length>{};
  auto initializer =
      [&]<std::size_t... Ids>(const std::index_sequence<Ids...> &) {
        return poly( // rref to values.
            (extract.template operator()<Ids>())...);
      };

  return initializer(helper);
}

template <std::size_t Res_length, typename fun>
  requires(Res_length == 1)
constexpr auto initialize(const fun &extract) {

  if constexpr (polynomial<decltype(extract.template operator()<0>())>) {
    return const_poly(extract.template operator()<0>());
  } else {
    return poly(extract.template operator()<0>());
  }
}

} // namespace detail

// Common type used to deduce binary operators.
template <typename T1, std::size_t N1, typename T2, std::size_t N2>
struct std::common_type<poly<T1, N1>, poly<T2, N2>> {
  using type = poly<typename std::common_type<T1, T2>::type, std::max(N1, N2)>;
};

template <detail::polynomial T1, typename T2> // T2 is not poly.
struct std::common_type<T1, T2> : std::common_type<T1, poly<T2, 1>> {};

template <typename T1, detail::polynomial T2> // T1 is not poly.
struct std::common_type<T1, T2> : std::common_type<poly<T1, 1>, T2> {};

namespace std {
template <typename... T>
using common_type_t = typename std::common_type<T...>::type;
}

template <typename T, std::size_t N = 0> class poly {
private:
  std::array<T, N> a;

public:
  // Copying and moving constructors require M<=N and type must be
  // convertible.
  template <typename U, std::size_t M>
    requires(M <= N && std::convertible_to<U, T>)
  constexpr poly(const poly<U, M> &p)
      : a{detail::initialize<N>([&]<std::size_t i>() -> T {
            if constexpr (i < M) {
              return p[i];
            } else {
              return T{};
            }
          }).a} {} // Calls initialize with lambda that returns value at i-th
                   // index. The returned type is poly<T, N>.

  template <typename U, std::size_t M>
    requires(M <= N && std::convertible_to<U, T>)
  constexpr poly(poly<U, M> &&p)
      : a{(detail::initialize<N>([&]<std::size_t i>() -> T {
             if constexpr (i < M) {
               return std::move(p[i]);
             } else {
               return T{};
             }
           }).a)} {} // Calls initialize with lambda that returns value at i-th
                     // index. The returned type is poly<T, N>.

  // Constructor taking arguments and converting them to T.
  template <typename... Args>
    requires(sizeof...(Args) <= N && ((std::convertible_to<Args, T>) && ...))
  constexpr poly(Args &&...args)
      : a{} {
        [&]<std::size_t... I>(std::index_sequence<I...>) {
            ((a[I] = std::forward<Args>(args)), ...);
        }(std::make_index_sequence<sizeof...(Args)>());

        if constexpr (!std::is_class_v<T>){
          for (std::size_t i = sizeof...(Args); i < N; ++i) a[i] = T{};
        }
      }

  template <typename U, std::size_t N2>
    requires(N2 <= N && std::convertible_to<U, T>)
  constexpr auto& operator=(const poly<U, N2> &other) {
    for (std::size_t i = 0; i < N2; ++i)
      a[i] = other[i];
    for (std::size_t i = N2; i < N; ++i)
      a[i] = T{};
    return *this;
  }

  template <typename U, std::size_t N2>
    requires(N2 <= N && std::convertible_to<U, T>)
  constexpr auto operator=(poly<U, N2> &&other) {
    for (std::size_t i = 0; i < N2; ++i)
      a[i] = std::move(other[i]);
    for (std::size_t i = N2; i < N; ++i)
      a[i] = T{};
    return *this;
  }

  // += and -= with polynomial operators.
  template <typename U, std::size_t M>
    requires(M <= N && std::convertible_to<U, T>)
  constexpr poly &operator+=(const poly<U, M> &p) {
    for (std::size_t i = 0; i < M; ++i)
      a[i] += p[i];
    return *this;
  }

  template <typename U, std::size_t M>
    requires(M <= N && std::convertible_to<U, T>)
  constexpr poly &operator-=(const poly<U, M> &p) {
    for (std::size_t i = 0; i < M; ++i)
      a[i] -= p[i];
    return *this;
  }

  // +=, -= or *= with constant.
  template <typename U>
    requires(std::convertible_to<U, T> && N > 0)
  constexpr poly &operator+=(const U &x) {
    a[0] += x;
    return *this;
  }

  template <typename U>
    requires(std::convertible_to<U, T> && N > 0)
  constexpr poly &operator-=(const U &x) {
    a[0] -= x;
    return *this;
  }

  template <typename U>
    requires(std::convertible_to<U, T>)
  constexpr poly &operator*=(const U &x) {
    for (std::size_t i = 0; i < N; i++)
      a[i] *= x;
    return *this;
  }

  // Unary minus operator, poly<T,0> doesn't do any constructors so it is fast.
  constexpr poly operator-() const { return poly<T, 0>{} - *this; }

  // operators [].
  constexpr T &operator[](const std::size_t &i) { return a[i]; }

  constexpr const T &operator[](const std::size_t &i) const { return a[i]; }

  // at implementation - version with arguments list.
  template <typename T2, typename... Args>
    requires(N > 0)
  constexpr auto at(const T2 &first_arg, const Args &...arg) const {
    auto solve = [&]<std::size_t i>(const auto &self) {
      if constexpr (i == N - 1) {
        return detail::get_value(a[i], arg...);
      } else {
        return detail::get_value(a[i], arg...) +
               first_arg * self.template operator()<i + 1>(self);
      }
    };

    return solve.template operator()<0>(solve);
  }

  template <typename... args>
    requires(N == 0 || sizeof...(args) == 0)
  constexpr auto at(args...) const {
    return *this;
  }

  // at implementation - version with std::array of arguments.
  template <typename U, std::size_t K>
  constexpr auto at(const std::array<U, K> &args) const {
    return std::apply(
        [&](auto &&...args) {
          return at(args...); // Calls at with const references only.
        },
        args);
  }

  constexpr std::size_t size() const { return N; }
};

// constructors deduction guide.
template <typename... args>
poly(args...) -> poly<std::common_type_t<args...>, sizeof...(args)>;

// Creates a poly object of size 1.
template <typename T, std::size_t N>
constexpr auto const_poly(poly<T, N>&& p) {
  poly<poly<T, N>, 1> q;
  q[0] = std::move(p);
  return q;
}

template <typename T, std::size_t N>
constexpr auto const_poly(const poly<T, N>& p) {
  poly<poly<T, N>, 1> q;
  q[0] = p;
  return q;
}

// binary operators

// operator + (only one is poly)
template <typename T1, typename T, std::size_t N>
  requires(!detail::polynomial<T1>)
constexpr auto operator+(const T1 &obj1, const poly<T, N> &obj2) {

  auto extract = [&]<std::size_t i>() {
    if constexpr (i == 0 && N >= 1) {
      return obj1 + obj2[i];
    } else {
      if constexpr (i == 0) {
        return obj1;
      } else {
        return obj2[i];
      }
    }
  };
  return detail::initialize<std::max(N, {1})>(extract);
}

template <typename T, std::size_t N, typename T2>
  requires(!detail::polynomial<T2>)
constexpr auto operator+(const poly<T, N> &obj1, const T2 &obj2) {
  return obj2 + obj1;
}

// operator - (only one is poly)
template <typename T1, typename T, std::size_t N>
  requires(!detail::polynomial<T1>)
constexpr auto operator-(const T1 &obj1, const poly<T, N> &obj2) {

  auto extract = [&]<std::size_t i>() {
    if constexpr (i == 0 && N >= 1) {
      return obj1 - obj2[i];
    } else {
      if constexpr (i == 0) {
        return obj1;
      } else {
        return -obj2[i];
      }
    }
  };
  return detail::initialize<std::max(N, {1})>(extract);
}

template <typename T, std::size_t N, typename T1>
  requires(!detail::polynomial<T1>)
constexpr auto operator-(const poly<T, N> &obj1, const T1 &obj2) {

  auto extract = [&]<std::size_t i>() {
    if constexpr (i == 0 && N >= 1) {
      return obj1[i] - obj2;
    } else {
      if constexpr (i == 0) {
        return obj2;
      } else {
        return obj1[i];
      }
    }
  };
  return detail::initialize<std::max(N, {1})>(extract);
}

// operator * (only one is poly)
template <typename T, typename T1, std::size_t N>
  requires(!detail::polynomial<T>)
constexpr auto operator*(const T &obj1, const poly<T1, N> &obj2) {
  if constexpr (N == 0) {
    return poly<std::common_type_t<T, T1>, 0>{};
  } else {
    auto extract = [&]<std::size_t i>() { return obj1 * obj2[i]; };
    return detail::initialize<std::max(N, {1})>(extract);
  }
}

template <typename T, std::size_t N, typename T2>
  requires(!detail::polynomial<T2>)
constexpr auto operator*(const poly<T, N> &obj1, const T2 &obj2) {
  return obj2 * obj1;
}

// Binary addition of two polys.
template <typename T, std::size_t N, typename T2, std::size_t N2>
constexpr auto operator+(const poly<T, N> &obj1, const poly<T2, N2> &obj2) {

  // Avoids initial creation of poly<c_type,...> (which costs call of defualt
  // constructors for all).
  auto extract = [&]<std::size_t i>() {
    if constexpr (i < N && i < N2) {
      return obj1[i] + obj2[i];
    } else {
      if constexpr (i < N) {
        return obj1[i];
      } else {
        return obj2[i];
      }
    }
  };
  if constexpr (std::max(N, N2) == 0) {
    return poly<std::common_type_t<T, T2>, 0>{};
  } else {
    return detail::initialize<std::max(N, N2)>(extract);
  }
}

// Binary minus of two polys.
template <typename T, std::size_t N, typename T2, std::size_t N2>
constexpr auto operator-(const poly<T, N> &obj1, const poly<T2, N2> &obj2) {
  // Avoids initial creation of poly<c_type,...> (which costs call of defualt
  // constructors for all).
  auto extract = [&]<std::size_t i>() {
    if constexpr (i < N && i < N2) {
      return obj1[i] - obj2[i];
    } else {
      if constexpr (i < N) {
        return obj1[i];
      } else {
        return -obj2[i];
      }
    }
  };
  if constexpr (std::max(N, N2) == 0) {
    return poly<std::common_type_t<T, T2>, 0>{};
  } else {
    return detail::initialize<std::max(N, N2)>(extract);
  }
}

//  Binary multiplication of two polys.
template <typename T, std::size_t N, typename T2, std::size_t N2>
  requires(N > 0 && N2 > 0)
constexpr auto operator*(const poly<T, N> &obj1, const poly<T2, N2> &obj2) {

  auto extract = [&]<std::size_t i>() { // extracts value at i-th index in
                                        // result.
    // Process range of correct indices - that i don't go outside of range,
    // in obj1 i go [minimun, maximum], and in obj2[i-maximum, i-minimum].
    constexpr std::size_t minimum_in_obj1 = i - std::min(i, N2 - 1);
    constexpr std::size_t maximum_in_obj1 = std::min(i, N - 1);

    // Indexes are always valid, not empty: maximum_in_obj1 >=
    // minimum_in_obj1

    constexpr auto helper =
        std::make_index_sequence<maximum_in_obj1 + 1 - minimum_in_obj1>{};

    auto inside_initializer = [&]<std::size_t... Ids>(
                                  const std::index_sequence<Ids...> &) {
      return ((obj1[minimum_in_obj1 + Ids] * obj2[i - Ids - minimum_in_obj1]) +
              ...);
    };

    return inside_initializer(helper);
  };

  return detail::initialize<N + N2 - 1>(extract);
}

template <typename T, std::size_t N, typename T2, std::size_t N2>
  requires(N == 0 || N2 == 0)
constexpr auto operator*(const poly<T, N> &, const poly<T2, N2> &) {
  return poly<std::common_type_t<T, T2>>{};
}

// Cross product of two polynomials.
// Recursion base case for when the first polynomial is not nested.
template <typename T1, std::size_t N1, typename T2, std::size_t N2>
  requires(!detail::polynomial<T1>)
constexpr auto cross(const poly<T1, N1> &p, const poly<T2, N2> &q) {

  auto extract = [&]<std::size_t i>() { return p[i] * q; };

  if constexpr (N1 == 0) {
    return poly<typename detail::replace_nested_type<T1, T2>::type, N2>{};
  } else {
    return detail::initialize<N1>(extract);
  }
}

// Case for when the first polynomial is nested.
template <typename T1, std::size_t N1, typename T2, std::size_t N2>
  requires(detail::polynomial<T1>)
constexpr auto cross(const poly<T1, N1> &p, const poly<T2, N2> &q) {

  auto extract = [&]<std::size_t i>() { return cross(p[i], q); };

  if constexpr (N1 == 0) {
    return poly<
        decltype(cross(std::declval<T1>(), std::declval<poly<T2, N2>>())), 0>{};
  } else {
    return detail::initialize<N1>(extract);
  }
}

#endif // POLY_H