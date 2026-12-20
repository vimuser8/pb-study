#pragma once
#include <array>
#include <cstdint>
#include <ostream>
#include <span>
#include <string>

using Bytes32 = std::array<uint8_t, 32>;

Bytes32 sha256(std::span<const uint8_t> data);

Bytes32 sha256(const std::string& s);

Bytes32 hash256(std::span<const uint8_t> data);

Bytes32 hash256(const std::string& s);

std::ostream& operator<<(std::ostream& os, const Bytes32& b);

std::string hex(std::span<const uint8_t> b);

