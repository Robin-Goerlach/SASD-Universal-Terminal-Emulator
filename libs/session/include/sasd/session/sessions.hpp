// SPDX-License-Identifier: MIT
#pragma once

#include <sasd/terminal/terminal.hpp>
#include <sasd/transport/transport.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>

namespace sasd::session {

// IDs are reusable slots within one registry. A token identifies exactly one
// successful opening of that slot; it is not a credential or a global ID.
using SessionId = std::size_t;
struct Token {
    SessionId id;
    std::uint64_t generation;
};
enum class State { connected, failed, closed };
enum class Error {
    none, unknown_session, stale_generation, invalid_state, invalid_transport,
    generation_exhausted, terminal_error, transport_error, transport_contract
};

struct Result {
    Error error = Error::none;
    terminal::Error terminal_error = terminal::Error::none;
    transport::Error transport_error = transport::Error::none;
    // Poll: accepted parser prefix. Send: reported written prefix (never replay).
    std::size_t count = 0;
    // Secondary abort failure while handling a primary error.
    transport::Error cleanup_error = transport::Error::none;
};
struct OpenResult { Result result; std::optional<Token> token; };
struct SessionSnapshot { State state; terminal::Snapshot screen; };
struct SnapshotResult { Result result; std::optional<SessionSnapshot> snapshot; };

// Synchronous, caller-serialized owner of independent sessions. No transport
// implementation, GUI, callbacks, policy grants, or automatic reconnect.
class Sessions {
public:
    static constexpr SessionId max_sessions = 16;
    static constexpr std::size_t receive_chunk = 4096;

    Sessions() = default;
    ~Sessions() noexcept;
    Sessions(const Sessions&) = delete;
    Sessions& operator=(const Sessions&) = delete;

    // Non-allocating preflight for a composition service; openSession repeats
    // these checks. No token is reserved and no transport is touched.
    Result checkOpen(SessionId id, std::size_t columns = 80, std::size_t rows = 24) const noexcept;
    // IDs 1..max_sessions. Consumes the supplied transport even on rejection.
    // Requires an idle adapter and a closed or previously unused slot.
    OpenResult openSession(SessionId id, std::unique_ptr<transport::Transport> adapter,
                           std::size_t columns = 80, std::size_t rows = 24) noexcept;
    Result closeSession(Token token) noexcept;
    Result abortSession(Token token) noexcept;
    // One bounded receive step; zero bytes is not an end-of-stream indication.
    Result pollReceived(Token token) noexcept;
    Result sendInput(Token token, std::span<const unsigned char> bytes) noexcept;
    Result resetSession(Token token) noexcept;
    // Retains the diagnostic screen of the current generation after disconnect.
    SnapshotResult getSessionSnapshot(Token token) const noexcept;

private:
    struct Slot {
        std::uint64_t generation = 0;
        State state = State::closed;
        std::unique_ptr<terminal::Terminal> engine;
        std::unique_ptr<transport::Transport> adapter;
    };
    static bool validId(SessionId id) noexcept;
    Result validate(Token token) const noexcept;
    Result validateConnected(Token token) const noexcept;
    static transport::Error discard(std::unique_ptr<transport::Transport>& adapter) noexcept;
    static Result fail(Slot& slot, Result reason) noexcept;
    static Result checkTransport(Slot& slot) noexcept;
    std::array<Slot, max_sessions> slots_{};
};
} // namespace sasd::session
