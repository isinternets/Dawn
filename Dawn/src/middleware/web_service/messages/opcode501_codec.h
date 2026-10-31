#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

#include "../web_service_envelope.h"

namespace dawn::middleware::web_service::messages::opcode501 {

/** Web Service opcode for the create-character request. */
inline constexpr std::uint16_t kOpcode = 501;

/** Bytes in the authored character-appearance header carried by a create request. */
inline constexpr std::size_t kAppearanceHeaderSize = 36;

/** The create-character request: the identity triple plus the authored appearance header. */
struct Request {
    std::uint8_t characterClass{};
    std::uint8_t gender{};
    std::uint8_t race{};
    /** Record byte order. Its values index per-race tables, so it only fits its own `race`. */
    std::array<std::uint8_t, kAppearanceHeaderSize> appearanceHeader{};
};

/**
 * Parses the create-character request body, a big-endian bitstream with no byte alignment.
 * Race, gender and class each carry a presence bit and a +0x80 bias; the header follows.
 * @param message Parsed Web Service envelope.
 * @param request Receives the creation fields, the header in record byte order.
 * @return False when the payload is short, a presence flag is clear, or a value is out of range.
 */
[[nodiscard]] bool parse_request(const Message& message, Request& request) noexcept;

/**
 * Encodes the create-character response: the status pair then the character object id.
 * @param message Parsed request whose envelope fields are echoed.
 * @param characterSoid Character object id; must be published in family 3.
 * @param output Caller-owned svc-11 response-body storage.
 * @param written Receives encoded response-body bytes.
 * @return True when the fixed response fits the output buffer.
 */
[[nodiscard]] bool encode_response(const Message& message,
                                   std::uint64_t characterSoid,
                                   std::span<std::byte> output,
                                   std::size_t& written) noexcept;

} // namespace dawn::middleware::web_service::messages::opcode501
