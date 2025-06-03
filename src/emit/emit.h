// src/emit/emit.h
#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include <nlohmann/json_fwd.hpp>

#include "../reading.h"

namespace zmq {
class context_t;
class socket_t;
}  // namespace zmq

namespace poller {

// PUB-socket JSON publisher. Each event goes out as a topic frame plus a JSON
// body frame.
class Publisher {
public:
    Publisher(const std::string& address, int port);
    ~Publisher();

    Publisher(Publisher&&) noexcept;
    Publisher& operator=(Publisher&&) noexcept;
    Publisher(const Publisher&) = delete;
    Publisher& operator=(const Publisher&) = delete;

    void publish(const std::string& topic, const nlohmann::json& body);

private:
    std::unique_ptr<zmq::context_t> ctx_;
    std::unique_ptr<zmq::socket_t> sock_;
};

// Payload builders (change_event.cpp / reach_event.cpp).
nlohmann::json make_change_event(const point& p, const reading& r);
nlohmann::json make_reach_event(const std::string& instrument, bool responding,
                                int64_t ts);

}  // namespace poller
