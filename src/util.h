#ifndef UTIL_H
#define UTIL_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

using Byte = std::uint8_t;

template <std::size_t N>
using ByteArray = std::array<Byte, N>;
using ByteVector = std::vector<Byte>;
using ByteView = std::span<const Byte>;

#endif