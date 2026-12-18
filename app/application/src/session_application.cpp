// SPDX-License-Identifier: MIT
#include <sasd/application/session_application.hpp>
#include <sasd/application/transport_factory.hpp>

#include <utility>

namespace sasd::application {

SessionApplication::SessionApplication(TransportFactory& factory) noexcept
    : factory_(factory) {}

OpenResult SessionApplication::openSession(session::SessionId id, std::size_t columns,
                                           std::size_t rows) noexcept {
    // Reject invalid requests before constructing an adapter. Session and core
    // own the validation rules; the application does not reimplement them.
    const auto ready = sessions_.checkOpen(id, columns, rows);
    if (ready.error != session::Error::none) {
        return {OpenError::session_rejected, ready, FactoryError::none, std::nullopt};
    }
    auto created = factory_.create(id);
    // A provider must never return a contradictory success/error payload.
    if ((created.error == FactoryError::none) != static_cast<bool>(created.adapter)) {
        return {OpenError::factory_contract, {}, created.error, std::nullopt};
    }
    if (created.error != FactoryError::none) {
        return {OpenError::factory_failure, {}, created.error, std::nullopt};
    }
    // The session rechecks the request and owns the adapter even on failure.
    auto opened = sessions_.openSession(id, std::move(created.adapter), columns, rows);
    const auto error = opened.result.error == session::Error::none
        ? OpenError::none : OpenError::session_rejected;
    return {error, opened.result, FactoryError::none, opened.token};
}

session::Result SessionApplication::closeSession(session::Token token) noexcept {
    return sessions_.closeSession(token);
}

session::Result SessionApplication::abortSession(session::Token token) noexcept {
    return sessions_.abortSession(token);
}

session::Result SessionApplication::pollReceived(session::Token token) noexcept {
    return sessions_.pollReceived(token);
}

session::Result SessionApplication::sendInput(session::Token token, std::span<const unsigned char> bytes) noexcept {
    return sessions_.sendInput(token, bytes);
}

session::Result SessionApplication::resetSession(session::Token token) noexcept {
    return sessions_.resetSession(token);
}

session::SnapshotResult SessionApplication::getSessionSnapshot(session::Token token) const noexcept {
    return sessions_.getSessionSnapshot(token);
}

} // namespace sasd::application
