#include <cstdint>
#include <expected>
#include <limits>
#include <print>

#include "util.hpp"

using bb::parse_fixed8, bb::ParseError;

static_assert(parse_fixed8("3000.12000000") == 300'012'000'000LL);
static_assert(parse_fixed8("0.00000001") == 1);
static_assert(parse_fixed8("100") == 10'000'000'000LL);
static_assert(parse_fixed8("92233720368.54775807") == std::numeric_limits<std::int64_t>::max());
static_assert(parse_fixed8("92233720368.54775808") == std::unexpected{ParseError::overflow});
static_assert(parse_fixed8("1.123456789") == std::unexpected{ParseError::precision});
static_assert(parse_fixed8("") == std::unexpected{ParseError::corrupted});
static_assert(parse_fixed8(".") == std::unexpected{ParseError::corrupted});
static_assert(parse_fixed8("1.2.3") == std::unexpected{ParseError::corrupted});
static_assert(parse_fixed8("-1") == std::unexpected{ParseError::corrupted});


auto main() -> int {
  std::println("{}: all passing", __FILE__);
}
