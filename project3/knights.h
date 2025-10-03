#ifndef KNIGHTS_H
#define KNIGHTS_H

#include <algorithm>
#include <compare>
#include <cstddef>
#include <initializer_list>
#include <limits>
#include <list>
#include <ostream>
#include <tuple>
#include <utility>

class Knight {
private:
  using gold_type = size_t;
  using weapon_type = size_t;
  using armor_type = size_t;

  gold_type gold;
  weapon_type weapon_class;
  armor_type armor_class;

  // Outputs a string representation of a knight's stats
  friend std::ostream &operator<<(std::ostream &os, const Knight &k) {
    os << "(" << k.gold << " gold, " << k.weapon_class << " weapon class, "
       << k.armor_class << " armour class)\n";
    return os;
  }

public:
  static constexpr gold_type MAX_GOLD = std::numeric_limits<gold_type>::max();

  constexpr Knight(gold_type g, weapon_type w, armor_type a)
      : gold(std::move(g)), weapon_class(std::move(w)),
        armor_class(std::move(a)) {}

  constexpr Knight(const Knight &) = default;
  constexpr Knight(Knight &&) = default;
  constexpr Knight &operator=(const Knight &) & = default;
  constexpr Knight &operator=(Knight &&) & = default;

  constexpr gold_type get_gold() const { return gold; }
  constexpr weapon_type get_weapon_class() const { return weapon_class; }
  constexpr armor_type get_armour_class() const { return armor_class; }

  constexpr void take_gold(const gold_type &amount) {
    gold += std::min(amount, MAX_GOLD - gold);
  }

  constexpr gold_type give_gold() { return std::exchange(gold, 0); }

  constexpr void change_weapon(weapon_type new_weapon_class) {
    weapon_class = std::move(new_weapon_class);
  }

  constexpr weapon_type give_up_weapon() {
    return std::exchange(weapon_class, 0);
  }

  constexpr void change_armour(armor_type new_armor_class) {
    armor_class = std::move(new_armor_class);
  }

  constexpr armor_type take_off_armour() {
    return std::exchange(armor_class, 0);
  }

  // Transfer stats of a knight to this one
  constexpr Knight &operator+=(Knight &other) & {
    take_gold(std::move(other.give_gold()));

    if (other.weapon_class > weapon_class)
      weapon_class = std::move(other.give_up_weapon());
    if (other.armor_class > armor_class)
      armor_class = std::move(other.take_off_armour());

    return *this;
  }

  constexpr Knight operator+=(Knight &other) && {
    return Knight(*this) += other;
  }

  // Returns a new knight combining stats from two knights by maximum
  friend constexpr Knight operator+(const Knight &lhs, const Knight &rhs) {
    gold_type combinedGold =
        (lhs.gold > MAX_GOLD - rhs.gold) ? MAX_GOLD : lhs.gold + rhs.gold;
    weapon_type bestWeapon = std::max(lhs.weapon_class, rhs.weapon_class);
    armor_type bestArmor = std::max(lhs.armor_class, rhs.armor_class);

    return Knight(std::move(combinedGold), std::move(bestWeapon),
                  std::move(bestArmor));
  }

  // Comparing knights by their capacity to beat one another in a duel
  constexpr std::weak_ordering operator<=>(const Knight &other) const {
    const auto [other_weapon, other_armor] =
        std::tie(other.weapon_class, other.armor_class);

    // First check if this knight can defeat the other outright
    if (weapon_class > other_armor && armor_class >= other_weapon)
      return std::weak_ordering::greater;
    if (other_weapon > armor_class && other_armor >= weapon_class)
      return std::weak_ordering::less;

    // Check if knights can penetrate other's armor
    if (weapon_class > other_armor && other_weapon > armor_class) {
      // Compare armor classes
      if (armor_class != other_armor)
        return armor_class <=> other_armor;

      // If armor is equal, compare weapon classes
      return weapon_class <=> other_weapon;
    }

    // In all other cases, it’s a draw
    return std::weak_ordering::equivalent;
  }

  // Equivalence inherited from the operator <=>
  constexpr bool operator==(const Knight &other) const {
    return (*this <=> other) == std::weak_ordering::equivalent;
  }
};

// Must be intialized at compile time and const - constexpr.
inline constexpr Knight TRAINEE_KNIGHT{0, 1, 1};

class Tournament {
private:
  using knights_container = std::list<Knight>;
  knights_container pretendants;
  knights_container eliminated;

public:
  Tournament(const Tournament &) = default;
  Tournament(Tournament &&) = default;
  Tournament &operator=(const Tournament &) & = default;
  Tournament &operator=(Tournament &&) & = default;

  // Initialises a tournament with a list of players or with a TRAINEE_KNIGHT
  // if the list was empty
  Tournament(std::initializer_list<Knight> players)
      : pretendants{std::move(players)} {
    if (pretendants.empty())
      pretendants.push_back(TRAINEE_KNIGHT);
  }

  // Returns the total number of knights in the tournament
  size_t size() const { return pretendants.size() + eliminated.size(); }

  // Adds a knight to the tournament, clears the list of eliminated knights
  Tournament &operator+=(Knight knight) & {
    eliminated.clear();
    pretendants.emplace_back(std::move(knight));
    return *this;
  }

  Tournament operator+=(Knight &knight) && {
    return Tournament(*this) += knight;
  }

  // Removes a knight from the tournament on matching gold and equality,
  // and clears the list of eliminated knight
  Tournament &operator-=(const Knight &knight) & {
    pretendants.remove_if([&knight](const Knight &current) {
      return knight.get_gold() == current.get_gold() &&
             knight.get_armour_class() == current.get_armour_class() &&
             knight.get_weapon_class() == current.get_weapon_class();
      // Note: knight == current is inadequate
    });

    eliminated.clear();
    return *this;
  }

  Tournament operator-=(Knight &knight) && {
    return Tournament(*this) -= knight;
  }

  // Outputs the current status of a tournament, showing the pretendant
  // knights (with "+") and the eliminated knights (with "-")
  friend std::ostream &operator<<(std::ostream &os, const Tournament &tour) {
    for (const auto &knight : tour.pretendants)
      os << "+ " << knight;
    for (const auto &knight : tour.eliminated)
      os << "- " << knight;
    os << "=\n";
    return os;
  }

  // Simulates the tournament by having knights fight in pairs. The winner of
  // each round is added back to the tournament, and the losers are eliminated
  knights_container::const_iterator play() & {
    eliminated.clear();

    while (pretendants.size() >= 2) {
      Knight first_player = std::move(pretendants.front());
      pretendants.pop_front();
      Knight second_player = std::move(pretendants.front());
      pretendants.pop_front();

      const auto fight_result = first_player <=> second_player;

      if (fight_result == std::weak_ordering::less)
        std::swap(first_player, second_player);

      // First player doesn't lose the fight, but maybe draws
      if (fight_result == std::weak_ordering::equivalent) {
        // First player draws
        eliminated.push_front(std::move(second_player));
        eliminated.push_front(std::move(first_player));

      } else {
        // Current first player wins
        pretendants.push_back(std::move(first_player += second_player));
        eliminated.push_front(std::move(second_player));
      }
    }

    return pretendants.cbegin();
  }

  // Returns an iterator pointing to the end of the list of pretendant
  // knights, used to indicate that there is no winner
  knights_container::const_iterator no_winner() const & {
    return pretendants.cend();
  }

  knights_container::const_iterator no_winner() const && = delete;
};

// Computes one of the pairs of weapon and armor classes that have the greatest
// difference between them across a list of knights
consteval std::pair<decltype(TRAINEE_KNIGHT.get_weapon_class()),
                    decltype(TRAINEE_KNIGHT.get_armour_class())>
max_diff_classes(const std::initializer_list<Knight> &knights) {

  decltype(TRAINEE_KNIGHT.get_weapon_class()) weaponClass = 0;
  decltype(TRAINEE_KNIGHT.get_armour_class()) armourClass = 0;

  constexpr auto abs_diff = [](const auto &arg1, const auto &arg2) {
    return std::max(arg1, arg2) - std::min(arg1, arg2);
  };

  for (const auto &knight : knights) {
    if (abs_diff(knight.get_weapon_class(), knight.get_armour_class()) >=
        abs_diff(weaponClass, armourClass)) {
      weaponClass = knight.get_weapon_class();
      armourClass = knight.get_armour_class();
    }
  }
  return {weaponClass, armourClass};
}

#endif // KNIGHTS_H