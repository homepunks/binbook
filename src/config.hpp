#pragma once

#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast/websocket/ssl.hpp>

#include <string_view>

namespace asio = boost::asio;
namespace ssl = boost::asio::ssl;
namespace beast = boost::beast;
namespace ws = boost::beast::websocket;
using tcp = asio::ip::tcp;
using ws_stream = ws::stream<beast::ssl_stream<beast::tcp_stream>>;

namespace bb::config {

inline constexpr std::string_view HOST = "stream.binance.com";
inline constexpr std::string_view PORT = "9443";
inline constexpr std::string_view TARGET = "/ws/ethusdt@trade";

} // bb::config
