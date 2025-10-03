export module counters;

import <array>;
import <cstddef>;
import <iostream>;
import <memory>;
import <string>;

import counter;
import counter_manager;
import fibbonaci_counter;
import geodec_counter;
import modulo_counter;
import safe_read;
import wrong_line;

int main() {
  std::string current_line;
  std::size_t line_num = 0;

  Counter_manager solver;

  while (std::getline(std::cin, current_line)) {
    ++line_num;

    try {
      if (current_line.size() < 2 or current_line[1] != ' ')
        throw Wrong_line();

      auto rest_of_line = current_line.substr(2, current_line.size() - 2);

      switch (current_line[0]) {
      case 'M': {
        auto [key, initial, modulo] = read_data<3>(rest_of_line);
        solver.add_counter(key,
                           std::make_unique<Modulo_counter>(initial, modulo));
        break;
      }
      case 'F': {
        auto [key, initial] = read_data<2>(rest_of_line);
        solver.add_counter(key, std::make_unique<Fibbonaci_counter>(initial));
        break;
      }
      case 'G': {
        auto [key, initial] = read_data<2>(rest_of_line);
        solver.add_counter(key, std::make_unique<Geodec_counter>(initial));
        break;
      }
      case 'D': {
        auto [key] = read_data<1>(rest_of_line);
        solver.remove_counter(key);
        break;
      }
      case 'P': {
        auto [key] = read_data<1>(rest_of_line);
        solver.print_value(key);
        break;
      }
      case 'A': {
        auto [ticks] = read_data<1>(rest_of_line);
        solver.perform_ticks(ticks);
        break;
      }
      default:
        throw Wrong_line();
      }

    } catch (const Wrong_line &) {
      std::cerr << "ERROR " << line_num << '\n';
    }
  }
}