#include <boost/asio.hpp>
#include <openssl/err.h>
#include <openssl/ssl.h>
#include <simdjson.h>

#include <print>
#include <cstdlib>
#include <chrono>
#include <format>
#include <string>
#include <exception>

#include "config.hpp"
#include "trade.hpp"

auto main() -> int {
  try { 
    asio::io_context io_ctx{};
    ssl::context ssl_ctx{ssl::context::tls_client};
    ssl_ctx.set_default_verify_paths();
    ssl_ctx.set_verify_mode(ssl::verify_peer);
    ws_stream ws{io_ctx, ssl_ctx};

    tcp::resolver resolver{io_ctx};
    const auto endpoints = resolver.resolve(bb::config::HOST, bb::config::PORT);
    auto& tcp_layer = beast::get_lowest_layer(ws);
    tcp_layer.expires_after(std::chrono::seconds{10});
    const auto ep = tcp_layer.connect(endpoints);
    tcp_layer.socket().set_option(tcp::no_delay(true));
    std::println("connected to {}:{}", ep.address().to_string(), ep.port());

    if (!SSL_set_tlsext_host_name(ws.next_layer().native_handle(), bb::config::HOST.data())) 
      throw beast::system_error{
          beast::error_code{static_cast<int>(::ERR_get_error()),
                            asio::error::get_ssl_category()}};
    ws.next_layer().set_verify_callback(ssl::host_name_verification(std::string{bb::config::HOST}));
    ws.next_layer().handshake(ssl::stream_base::client);
    std::println("tls handshake ok");

    tcp_layer.expires_never();
    ws.set_option(ws::stream_base::timeout::suggested(beast::role_type::client));
    ws.handshake(std::format("{}:{}", bb::config::HOST, bb::config::PORT), bb::config::TARGET);
    std::println("ws handshake ok, reading {}", bb::config::TARGET);

    beast::flat_buffer buf{};
    simdjson::ondemand::parser parser;
    while (true) {
      buf.clear();
      beast::error_code ec;
      ws.read(buf, ec);
      if (ec == ws::error::closed) {
        std::println("server closed connection");
        break;
      }
      if (ec) throw beast::system_error{ec};

      const std::string_view json{static_cast<const char*>(buf.cdata().data()), buf.size()};
      std::println("{}", beast::buffers_to_string(buf.data()));
      if (const auto t = bb::parse_trade(parser, json))
        std::println("{} price={} qty={}", t->id, t->price, t->qty);
      else {
        std::println(stderr, "bad json: {}", json);
      }
    }
  } catch (const std::exception& e) {
    std::println(stderr, "error: {}", e.what());
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
