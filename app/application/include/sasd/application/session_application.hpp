// SPDX-License-Identifier: MIT
#pragma once

#include <sasd/session/sessions.hpp>
#include <cstddef>
#include <optional>
#include <span>

namespace sasd::application {

class TransportFactory;
enum class FactoryError { none, unavailable, allocation_failed };
enum class OpenError { none, session_rejected, factory_failure, factory_contract };
struct OpenResult {
    OpenError error;
    session::Result session_result;
    FactoryError factory_error;
    std::optional<session::Token> token;
};

// The presentation invokes this named use-case API. It never needs a transport
// handle or direct access to the terminal engine. One service owns one registry;
// clients must serialize calls and use tokens from that registry only.
class SessionApplication {
public:
    // The injected factory must outlive the application. Neither is global.
    explicit SessionApplication(TransportFactory& factory) noexcept;
    SessionApplication(const SessionApplication&) = delete;
    SessionApplication& operator=(const SessionApplication&) = delete;

    OpenResult openSession(session::SessionId id, std::size_t columns = 80,
                           std::size_t rows = 24) noexcept;
    session::Result closeSession(session::Token token) noexcept;
    session::Result abortSession(session::Token token) noexcept;
    session::Result pollReceived(session::Token token) noexcept;
    session::Result sendInput(session::Token token, std::span<const unsigned char> bytes) noexcept;
    session::Result resetSession(session::Token token) noexcept;
    session::SnapshotResult getSessionSnapshot(session::Token token) const noexcept;
private:
    TransportFactory& factory_;
    session::Sessions sessions_;
};

} // namespace sasd::application
