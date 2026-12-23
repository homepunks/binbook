#pragma once

#include "simdjson.h"

#include <cstdint>
#include <expected>
#include <string_view>

#include "util.hpp"

namespace bb {

struct Trade {
  std::int64_t event_time{};
  std::int64_t id{};
  std::int64_t price{};
  std::int64_t qty{};
  std::int64_t trade_time{};
  bool buyer_is_maker{};
};

[[nodiscard]]
inline auto parse_trade(simdjson::ondemand::parser& parser, std::string_view json) -> std::expected<Trade, ParseError> {
  const simdjson::padded_string padded{json};
  simdjson::ondemand::document doc{};
  if (parser.iterate(padded).get(doc)) return std::unexpected{ParseError::corrupted};

  Trade t{};
  std::string_view p, q;
  if (doc["E"].get(t.event_time) || doc["t"].get(t.id) ||
      doc["p"].get(p) || doc["q"].get(q) ||
      doc["T"].get(t.trade_time) || doc["m"].get(t.buyer_is_maker))
    return std::unexpected{ParseError::corrupted};

  const auto price = parse_fixed8(p);
  if (!price) return std::unexpected{price.error()};
  const auto qty = parse_fixed8(q);
  if (!qty) return std::unexpected{qty.error()};
  t.price = *price;
  t.qty = *qty;
  return t;
}

} // bb
