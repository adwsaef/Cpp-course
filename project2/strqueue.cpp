#include "strqueue.h"
#include <cassert>
#include <limits>
#include <list>
#include <memory>
#include <string>
#include <vector>

namespace {

using id_t = unsigned long;

using strqueue_t = std::list<std::string>;
using queue_container = std::vector<std::unique_ptr<strqueue_t>>;

#ifdef NDEBUG
constexpr bool debug = false;
#else
constexpr bool debug = true;
#endif

// pack is helper function that prepares argument to be printed for debug.
// std::strings should be in quotation, and nullptr should be printed as NULL.
// C-style std::strings are converted to std::string or NULL.
template <typename T> inline T pack(T arg) { return arg; }
template <> inline std::string pack(std::string arg) { return '"' + arg + '"'; }
inline std::string pack(std::nullptr_t) { return "NULL"; }
inline std::string pack(const char *arg) {
  return arg ? pack(std::string(arg)) : pack(nullptr);
}

// Helper functions providing data and initializing debug_output,
// avoiding static initalization fiasco.
queue_container &data() {
  static queue_container ans;
  return ans;
}

const strqueue_t &empty_queue() {
  static strqueue_t ans;
  return ans;
}

// Called in the beginning of implemented shared function, prints its arguments.
template <typename... arguments>
void function_called(const std::string &function_name,
                     const arguments &...args) {
  if constexpr (debug) {
    bool first = true;
    ((std::cerr << (first ? (first = false, function_name + '(') : ", ")
                << pack(args)),
     ...)
        << ")\n";
  }
}

template <> void function_called(const std::string &function_name) {
  if constexpr (debug)
    std::cerr << function_name << "()\n";
}

// Called when function returns data, printing information about that.

template <typename Arg>
const Arg &return_function(const std::string &function_name, const Arg &arg) {
  if constexpr (debug)
    std::cerr << function_name << " returns " << pack(arg) << "\n";
  return arg;
}

void return_function(const std::string &function_name) {
  if constexpr (debug)
    std::cerr << function_name << " done\n";
}

// Called when function detects wrong aguments.

void fail_error(const std::string &function_name) {
  if constexpr (debug)
    std::cerr << function_name << " failed\n";
}

void q_not_exist_error(const std::string &function_name, const id_t id) {
  if constexpr (debug)
    std::cerr << function_name << ": queue " << id << " does not exist\n";
}

void string_not_in_q_error(const std::string &function_name, const id_t id,
                           const std::size_t position) {

  if constexpr (debug)
    std::cerr << function_name << ": queue " << id
              << " does not contain string at position " << position << "\n";
}

// Helper function checking, if queue with id exists.

bool strqueue_exists(const id_t id) {
  return static_cast<std::size_t>(id) < data().size() and data()[id];
}

// Implementation of shared functions.

extern "C" {

id_t strqueue_new() {
  const static std::string function_name = "strqueue_new";
  function_called(function_name);

  // There must be never given ID, I intend to give as id current data().size().
  assert(data().size() <= std::numeric_limits<id_t>::max());

  data().emplace_back(new strqueue_t);
  return return_function(function_name, static_cast<id_t>(data().size() - 1));
}

void strqueue_delete(const id_t id) {
  const static std::string function_name = "strqueue_delete";
  function_called(function_name, id);

  if (!strqueue_exists(id))
    return q_not_exist_error(function_name, id);

  data()[id].reset();
  return_function(function_name);
}

std::size_t strqueue_size(const id_t id) {
  const static std::string function_name = "strqueue_size";
  function_called(function_name, id);

  if (!strqueue_exists(id)) {
    q_not_exist_error(function_name, id);
    return return_function(function_name, 0);
  }

  return return_function(function_name, data()[id]->size());
}

void strqueue_insert_at(id_t id, std::size_t position, const char *str) {
  const static std::string function_name = "strqueue_insert_at";
  function_called(function_name, id, position, str);

  if (!str)
    return fail_error(function_name);

  if (!strqueue_exists(id))
    return q_not_exist_error(function_name, id);

  // If position is too big, make it, so str will be added in the back.
  position = std::min(position, data()[id]->size());

  data()[id]->emplace(std::next(data()[id]->begin(), position), str);
  return_function(function_name);
}

void strqueue_remove_at(const id_t id, const std::size_t position) {
  const static std::string function_name = "strqueue_remove_at";
  function_called(function_name, id, position);

  if (!strqueue_exists(id))
    return q_not_exist_error(function_name, id);

  if (position >= data()[id]->size())
    return string_not_in_q_error(function_name, id, position);

  data()[id]->erase(std::next(data()[id]->begin(), position));
  return_function(function_name);
}

const char *strqueue_get_at(const id_t id, const std::size_t position) {
  const static std::string function_name = "strqueue_get_at";
  function_called(function_name, id, position);

  if (!strqueue_exists(id)) {
    q_not_exist_error(function_name, id);
    return return_function(function_name, nullptr);
  }

  if (position >= data()[id]->size()) {
    string_not_in_q_error(function_name, id, position);
    return return_function(function_name, nullptr);
  }

  return return_function(function_name,
                         std::next(data()[id]->begin(), position)->c_str());
}

void strqueue_clear(const id_t id) {
  const static std::string function_name = "strqueue_clear";
  function_called(function_name, id);

  if (!strqueue_exists(id))
    return q_not_exist_error(function_name, id);

  data()[id]->clear();
  return_function(function_name);
}

int strqueue_comp(const id_t id1, const id_t id2) {
  const static std::string function_name = "strqueue_comp";
  function_called(function_name, id1, id2);

  // If queue with id1 or id2 doesn't exist, replace it with empty queue and
  // report that.
  const auto queue1 =
      strqueue_exists(id1)
          ? data()[id1].get()
          : (q_not_exist_error(function_name, id1), &empty_queue());
  const auto queue2 =
      strqueue_exists(id2)
          ? data()[id2].get()
          : (q_not_exist_error(function_name, id2), &empty_queue());

  // If (*queue1 > *queue2) I return 1-0=1. If (*queue1 < *queue2) I return
  // 0-1=-1. Otherwise I return 0.
  return return_function(function_name,
                         (*queue1 > *queue2) - (*queue1 < *queue2));
}

} // extern "C"

} // namespace
