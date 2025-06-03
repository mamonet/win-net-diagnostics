// src/emit/emit.cpp
#include "emit.h"

#include <nlohmann/json.hpp>
#include <zmq.hpp>

namespace poller {

Publisher::Publisher(const std::string& address, int port)
    : ctx_(std::make_unique<zmq::context_t>(1)),
      sock_(std::make_unique<zmq::socket_t>(*ctx_, zmq::socket_type::pub)) {
    const std::string ep = "tcp://" + address + ":" + std::to_string(port);
    sock_->bind(ep);
}

Publisher::~Publisher() = default;
Publisher::Publisher(Publisher&&) noexcept = default;
Publisher& Publisher::operator=(Publisher&&) noexcept = default;

void Publisher::publish(const std::string& topic, const nlohmann::json& body) {
    const std::string payload = body.dump();
    sock_->send(zmq::buffer(topic), zmq::send_flags::sndmore);
    sock_->send(zmq::buffer(payload), zmq::send_flags::none);
}

}  // namespace poller
