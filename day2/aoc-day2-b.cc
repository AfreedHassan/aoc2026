#include <algorithm>
#include <filesystem>
#include <fstream>
#include <print>
#include <ranges>

auto readFile(const std::filesystem::path &path) -> std::string {
  std::ifstream in(path);
  std::string s{std::istreambuf_iterator<char>(in), {}};
  s.erase(s.find_last_not_of("\r\n") + 1);
  return s;
}

auto solve(std::string &program) -> uint64_t {
  constexpr std::string_view kPattern{"roygbvroygbv"};
  constexpr std::size_t kLen = kPattern.size() / 2;

  auto rotate = [&](std::size_t pivot) {
    return kPattern | std::views::drop(pivot) | std::views::take(kLen);
  };

  uint64_t d = std::ranges::fold_left(
      std::views::iota(program.begin(), program.end()), std::uint64_t{0},
      [&](uint64_t dist, std::string::iterator cur) -> uint64_t {
        auto window = std::ranges::subrange(cur, program.end());
        auto aheadReversed = rotate((dist % kLen) + 1) | std::views::reverse;

        auto it = std::ranges::find_if(aheadReversed, [&](const char c) {
          return std::ranges::contains(window, c);
        });
        std::ranges::iter_swap(cur, std::ranges::find(window, *it));

        return dist + std::ranges::distance(it, aheadReversed.end());
      });
  return d;
}

auto main(int argc, char **argv) -> int {
  std::string input = argc > 1 ? argv[1] : readFile("input.txt");
  auto d = solve(input);
  std::println("d={}, prog={}", d, input);
  return 0;
}

