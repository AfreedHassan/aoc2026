#include <algorithm>
#include <filesystem>
#include <fstream>
#include <print>
#include <algorithm>
#include <ranges>

auto readFile(const std::filesystem::path &path) -> std::string {
  std::ifstream in(path);
  return {std::istreambuf_iterator<char>(in), {}};
}

auto solve(std::string_view input) -> uint64_t {
	constexpr std::string_view kPattern{"roygbvroygbv"};
	constexpr std::size_t kLen = kPattern.size() / 2;

	auto rotate = [&](std::size_t pivot) {
		return kPattern | std::views::drop(pivot) | std::views::take(kLen);
	};

	uint64_t d = std::ranges::fold_left(input, uint64_t{0}, [&](uint64_t acc, char c) -> uint64_t {
			std::string_view ahead = rotate((acc % kLen) + 1);
			return acc + ahead.find(c) + 1;
	});

	return d;
}

auto main(int argc, char **argv) -> int {
  const std::string input = readFile(argc > 1 ? argv[1] : "sample.txt");
	auto ans = solve(input);
	std::println("{}", ans);
  return 0;
}


