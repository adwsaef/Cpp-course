#ifndef BINDER_H
#define BINDER_H

#include <cassert>
#include <cstddef>
#include <exception>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace cxx {

template <typename K, typename V>
class binder {
 private:
  struct wrapper {
    V value;
    typename std::map<K, typename std::list<wrapper>::iterator>::iterator
        iterator_to_map;
  };

  struct data {
    std::map<K, typename std::list<wrapper>::iterator> sorted;
    std::list<wrapper> in_order;
    mutable bool reference_given = false;  // Read may change this variable.

    auto force_insert(const K &k) {  // Checks if there exists node with Key k,
                                     // (it must not exist). Creates that node.
      auto [res, success] = sorted.try_emplace(k, in_order.end());
      if (!success)
        throw std::invalid_argument(
            "insert failed, element with same key exists\n");
      return res;
    }

    void insert_front(const K &k, const V &v) {
      auto map_pos = force_insert(k);  // May fail, state is unchanged.

      try {
        in_order.emplace_front(
            v, map_pos);                     // In case of failure,
                                             // map must be fixed.
        map_pos->second = in_order.begin();  // does not throw.
        reference_given = false; // reference is not valid.
      } catch (...) {
        sorted.erase(map_pos);
        throw;
      }
    }

    void insert_after(const K &prev_k, const K &k, const V &v) {
      auto position = sorted.find(prev_k);
      if (position == sorted.end())
        throw std::invalid_argument(
            "insert failed, element with given previous key, doesn't exist\n");

      auto map_pos = force_insert(k);  // May fail, state is unchanged.

      try {
        auto list_position =
            in_order.emplace(std::next(position->second), v,
                             map_pos);  // In case of failure, map must be fixed.
        map_pos->second = list_position; // reference is not valid.

        reference_given = false; 
      } catch (...) {
        sorted.erase(map_pos);
        throw;
      }
    }

    void remove(K const &k) {
      auto it = sorted.find(k);  // May fail.

      if (it == sorted.end())
        throw std::invalid_argument("nothing to remove\n");

      in_order.erase(it->second);  // Erases with given iterator doesn't throw.
      sorted.erase(it);
      
      reference_given = false;
    }

    V &read(K const &k, bool to_edit) const {
      auto tmp = sorted.find(k);

      if (tmp == sorted.end())
        throw std::invalid_argument("nothing to read\n");

      if (to_edit)
        reference_given = true;
      // If find does not throw and finds element, it is correct.
      return tmp->second->value;
    }
  };

  static std::shared_ptr<data> create_copy(const std::shared_ptr<data> &other) {
    // Creates copy of data pointed by other, new iterators are valid.
    std::shared_ptr<data> res = std::make_shared<data>();
    for (auto it = other->in_order.rbegin(); it != other->in_order.rend(); ++it)
      res->insert_front(it->iterator_to_map->first, it->value);

    return res;
  }

  // Copies object, operation on returned object must have strong safety.
  static std::shared_ptr<data> get_object(const std::shared_ptr<data> &other) {
    if (other.use_count() > 1)
      return create_copy(other);
    if (other.use_count())
      return other;  // Used by one, no need to copy. Temporarily other is used
                     // by two.
    return std::make_shared<data>();
  }

  std::shared_ptr<data> value;

 public:
  binder() noexcept : value{} {}
  binder(const binder &other) {
    if (!other.value)
      return;
    if (other.value->reference_given) {
      value = create_copy(other.value);
    } else {
      value = other.value;
    }
  }

  // Resets other value.
  binder(binder &&other) noexcept : value{std::move(other.value)} {}

  //  assume: if value->reference_given!=0, then only I own value.
  binder &operator=(binder other) {
    if (!other.value) {
      value.reset();
    } else {
      if (other.value->reference_given) {
        value = create_copy(other.value);
      } else {
        value = other.value;
      }
    }
    return *this;
  }

  void insert_front(const K &k, const V &v) {
    auto copy = get_object(value);

    copy->insert_front(k, v);
    // If copy or insert_fron failed, state is unchanged.
    value = copy;
  }

  void insert_after(const K &prev_k, const K &k, const V &v) {
    auto copy = get_object(value);

    copy->insert_after(prev_k, k, v);
    // If copy or insert_fron failed, state is unchanged.
    value = copy;
  }

  void remove() {
    if (!value or value->sorted.empty())
      throw std::invalid_argument(
          "0 argument removed, called on empty structure\n");

    // Directly call remove with key of first element.
    remove(value->in_order.begin()->iterator_to_map->first);
  }

  void remove(const K &k) {
    auto copy = get_object(value);

    copy->remove(k);

    value = copy;
  }

  V &read(K const &k) {
    auto copy = get_object(value);

    V &res = copy->read(k, true);
    value = copy;
    return res;
  }

  const V &read(const K &k) const {
    if (!value)
      throw std::invalid_argument("read called on empty structure\n");
    return value->read(k, false);
  }

  void clear() noexcept { value.reset(); }

  std::size_t size() const noexcept {
    if (!value)
      return 0;
    return value->sorted.size();
  }

  class const_iterator {
   private:
    using inside_iterator = typename std::list<wrapper>::const_iterator;

    const data *origin{};
    std::optional<inside_iterator> it{};

    // Optional empty constructor is noexcept.
    const_iterator(const data *origin2) noexcept : origin{origin2}, it{} {}

    // Used only with std::list cbegin or cend returned value, guaranted to
    // nothrow.
    const_iterator(inside_iterator &&it2, const data *origin2) noexcept
        : origin{origin2}, it{std::move(it2)} {}

   public:
    using difference_type = std::ptrdiff_t;
    using value_type = V;

    const_iterator() noexcept = default;

    const_iterator(const const_iterator &) noexcept(
        std::is_nothrow_copy_constructible_v<inside_iterator>) = default;
    const_iterator(const_iterator &&) noexcept(
        std::is_nothrow_move_constructible_v<inside_iterator>) = default;

    // Iterator satisfies strong safety.
    const_iterator &operator=(const const_iterator &other) noexcept(
        std::is_nothrow_copy_assignable_v<inside_iterator>) {
      it = other.it;          // May fail;
      origin = other.origin;  // noexcept
      return *this;
    }

    const_iterator &operator=(const_iterator &&other) noexcept(
        std::is_nothrow_move_assignable_v<inside_iterator>) {
      it = std::move(other.it);
      origin = std::move(other.origin);
      return *this;
    }

    // ++ operators are illegal when iterator of empty list - only then optional
    // may be empty. noexcept if operator ++ on iterator noexcept.
    const_iterator &
    operator++() noexcept(noexcept(++std::declval<inside_iterator>())) {
      assert(it.has_value());
      ++*it;
      return *this;
    }

    // noexcept if operator ++ on *this noexcept and copying noexcept.
    const_iterator operator++(int) noexcept(
        noexcept(++std::declval<const_iterator>()) &&
        std::is_nothrow_copy_constructible_v<const_iterator>) {
      auto temp{*this};
      ++*this;
      return temp;
    }

    // -> operators are illegal on empty lists two.
    // Noexcept if operator -> on iterator noexcept.
    const value_type &operator*() const
        noexcept(noexcept(std::declval<inside_iterator>()->value)) {
      assert(it.has_value());
      return (*it)->value;
    }

    // Noexcept if operator -> on iterator noexcept.
    value_type const *operator->() const
        noexcept(noexcept(std::declval<inside_iterator>()->value)) {
      assert(it.has_value());
      return &(*it)->value;
    }

    // Noexcept if operator == on iterator noexcept.
    bool operator==(const const_iterator &other) const
        noexcept(noexcept(std::declval<inside_iterator>() ==
                          std::declval<inside_iterator>())) {
      // Ensure fast comparison as stl iterator comparator of different
      // containers is UB.
      return origin == other.origin && it == other.it;
    }

    // Noexcept if operator != on iterator noexcept.
    bool operator!=(const const_iterator &other) const
        noexcept(noexcept(std::declval<inside_iterator>() !=
                          std::declval<inside_iterator>())) {
      // Ensure fast comparison as stl iterator comparator of different
      // containers is UB.
      return origin != other.origin || it != other.it;
    }

    friend binder;
  };

  static_assert(std::forward_iterator<binder<K, V>::const_iterator>);

  // Both private const_iterator constructors are noexcept.
  const_iterator cbegin() const noexcept {
    if (!value)
      return const_iterator{nullptr};
    return const_iterator{value->in_order.cbegin(), &*value};
  }

  const_iterator cend() const noexcept {
    if (!value)
      return const_iterator{nullptr};
    return const_iterator(value->in_order.cend(), &*value);
  }
};

}  // namespace cxx

#endif  // BINDER_H