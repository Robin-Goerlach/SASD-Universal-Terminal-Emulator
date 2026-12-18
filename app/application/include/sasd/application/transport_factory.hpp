// SPDX-License-Identifier: MIT
#pragma once

#include <sasd/application/session_application.hpp>
#include <memory>

namespace sasd::application {

struct FactoryResult {
    FactoryError error;
    std::unique_ptr<transport::Transport> adapter;
};

// Composition-root dependency, not a presentation action. A factory in this
// prototype may construct only an idle, in-memory adapter or test double.
// Construction cannot open a connection, perform I/O or call into the service.
// On failure it returns an error and no adapter.
class TransportFactory {
public:
    virtual ~TransportFactory() = default;
    virtual FactoryResult create(session::SessionId id) noexcept = 0;
};

} // namespace sasd::application
