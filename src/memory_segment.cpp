#include <cstdint>
#include <stdexcept>
#include "memory_segment.h"
#include "util.h"

namespace {

/**
 * Read byte_length bytes and reassemble them in a BE-order sum.
 * 
 * @throws std::out_of_range if the byte length exceeds the provided byte
 *         stream. TODO: Should probably not care about it here and let
 *                       a caller handle it.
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

}

std::string MemorySegment::get_ascii_identifier() const {
    bool empty {true};
    char ident[4] {};
    for (std::size_t i = 0; i < SEGMENT_LENGTH; i++) {
        ident[i] = ascii_ident_bytes[i];
        if (ascii_ident_bytes[i] != 0) {
            empty = false;
        }
    }

    if (empty) {
        return std::string {};
    }

    return std::string {ident};
}

const Segment MemorySegment::get_ascii_ident_bytes() const {
    return ascii_ident_bytes;
}

const std::vector<int> MemorySegment::get_data_segment_bytes() const {
    return data_segment_bytes;
}

const Segment MemorySegment::get_data_length_bytes() const {
    return data_length_bytes;
}

const Segment MemorySegment::get_crc_bytes() const {
    return crc_check_bytes;
}

int MemorySegment::size() const {
    if (!is_ready())
        return 0;

    // Data length, ASCII header, and CRC check are always 4 bytes.
    // The only variable length is the data segment.
    return (SEGMENT_LENGTH * 3) + data_segment_bytes.size();
}

int MemorySegment::get_data_segment_length() const {
    return data_segment_bytes.capacity();
}

bool MemorySegment::is_ready() const {
    return has_read_data;
}

/**
 * Reads the provided data stream (converted into an std::span) beginning at
 * the given offset. This function assumes that byte 0 of the offset is the
 * beginning of the data length chunk of a new member chunk.
 * 
 * @throws std::out_of_range if the data segment length is calculated to be
 *         larger than the bytestream that follows.
 */
void MemorySegment::read_data_stream(
    ByteView bytes,
    const std::size_t offset)
{
    /*
        We have an arrangement of bytes that we are reading in. This assumes
        that the byte stream we have received has been previously validated
        as a good PNG file.
    */

    // The first 4 bytes represent the data length.
    std::uint32_t data_segment_length {read_be_bytes(bytes, offset, 4)};
    
    // Check -- does data length exceed the bytestream?
    if (offset + data_segment_length > bytes.size()) {
        throw std::out_of_range(
            "Data segment indicated a length longer than bytestream.");
    }

    for (std::size_t i = DATA_LENGTH_INDEX; 
        i < SEGMENT_LENGTH; 
        i++)
    {
        data_length_bytes[i] = bytes[offset + i];
    }
    crc_check_index = DATA_SEGMENT_INDEX + data_segment_length;
    data_segment_bytes.resize(data_segment_length);

    // Indicies 4-7 represent the ASCII identifier code for the segment.
    std::size_t ascii_i {0};
    for (std::size_t i = ASCII_IDENT_INDEX;
        i < (SEGMENT_LENGTH + ASCII_IDENT_INDEX);
        i++)
    {
        ascii_ident_bytes[ascii_i++] = bytes[offset + i]; 
    }

    // Indicies 8 to [data_length - 1] represents the data segment.
    std::size_t segment_i {0};
    for (std::size_t i = DATA_SEGMENT_INDEX;
        i < DATA_SEGMENT_INDEX + data_segment_bytes.capacity() - 1;
        i++)
    {
        data_segment_bytes[segment_i++] = bytes[offset + i];
    }

    std::size_t crc_i {0};
    for (std::size_t i = crc_check_index;
        i < crc_check_index + SEGMENT_LENGTH;
        i++)
    {
        crc_check_bytes[crc_i++] = bytes[offset + i];
    }

    has_read_data = true;
}

MemorySegment::operator bool() const {
    return is_ready();
}