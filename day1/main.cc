#include <charconv>
#include <filesystem>
#include <flat_map>
#include <fstream>
#include <print>

auto readFile(const std::filesystem::path &path) -> std::string {
  std::ifstream in(path);
  return {std::istreambuf_iterator<char>(in), {}};
}

template <class Cmp> 
auto solve(std::string_view input, Cmp cmp) -> uint64_t {
  constexpr auto parseNumeric = [](std::string_view sv) -> uint64_t {
    uint64_t value{};
    auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);
    if (ec != std::errc{} || ptr != sv.data() + sv.size())
      throw std::invalid_argument(std::format("NaN: {}", sv));
    return value;
  };

  auto nums = input | std::views::split('\n') |
      std::views::transform([](auto r) { return std::string_view(r); }) |
      std::views::filter([](std::string_view sv) { return !sv.empty(); }) |
      std::views::transform(parseNumeric);

  std::flat_map<int, int> mp{};
  std::ranges::for_each(nums, [&mp](int n) { ++mp[n]; });

  auto [keys, counts] = std::move(mp).extract();
  auto byFreq = std::views::zip(counts, keys);
  std::ranges::partial_sort(byFreq, std::ranges::next(byFreq.begin(), 3, byFreq.end()), cmp);
  return std::ranges::fold_left(keys | std::views::take(3), uint64_t{1}, std::multiplies{});
}

auto main(int argc, char **argv) -> int {
  const std::string input = readFile(argc > 1 ? argv[1] : "sample.txt");
  uint64_t ans = solve(input, std::ranges::greater{});
	std::println("{}", ans);
  return 0;
}
