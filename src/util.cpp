#include "util.h"

/**
 * Read byte_length bytes and reassemble them in a BE-order sum.
 * 
 * @param bytes A container convertable to an std::span object.
 * @param offset The number of bytes offset from the start of the span object.
 * @param byte_length The number of bytes that compose the BE number to read.
 * 
 * @returns A std::uint32_t representing the BE number read in.
 */
std::uint32_t read_be_bytes(
    ByteView bytes,
    std::size_t offset,
    std::size_t byte_length
) {
    std::uint32_t total {0};
    for (std::size_t i = 0; i < byte_length; i++) {
        total |= bytes[offset + i];
        if (i < byte_length - 1) {
            total <<= 8;
        }
    }
    return total;
}