#pragma once

#include <cstdint>
#include <expected>
#include <string_view>
#include <limits>

namespace bb {

enum class ParseError { corrupted, overflow, precision };

static inline constexpr std::int64_t pow10[] = {
    1LL, 10LL, 100LL, 1'000LL, 10'000LL,
    100'000LL, 1'000'000LL, 10'000'000LL, 100'000'000LL
};

[[nodiscard]]
constexpr auto parse_fixed8(std::string_view s) -> std::expected<std::int64_t, ParseError> {
  constexpr auto max = std::numeric_limits<std::int64_t>::max();
  std::int64_t value{};
  bool at_frac{false}, has_digit{false};
  int frac_digits{};

  for (const char c : s) {
    if (c == '.') {
      if (at_frac) return std::unexpected{ParseError::corrupted};
      at_frac = true;
      continue;
    }
    if (c < '0' || c > '9') return std::unexpected{ParseError::corrupted};
    if (at_frac && ++frac_digits > 8) return std::unexpected{ParseError::precision};

    const int digit = c - '0';
    if (value > (max - digit) / 10) return std::unexpected{ParseError::overflow};
    value = value * 10 + digit;
    has_digit = true;
  }
  
  if (!has_digit) return std::unexpected{ParseError::corrupted};
  const auto scale = pow10[8 - frac_digits];
  if (value > max / scale) return std::unexpected{ParseError::overflow};
  return value * scale;
}

} // bb
