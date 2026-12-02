#include <stdexcept>
#include <utility>
#include "memory_segment.h"
#include "png_parse.h"
#include "util.h"

/**
 * Creates a valid PNG Parse. Has a number of throws if the file is in an
 * invalid state.
 * 
 * Throws std::length_error if the bytestream is not a valid length (a valid
 * PNG file is a minimum of 57 bytes.)
 */
std::optional<PNGParse> PNGParse::create(ByteView bytes) {
    // Throw std::length_error if bytestream is invalid length.
    if (bytes.size() < MINIMUM_BYTES) {
        throw std::length_error(
            "Provided bytestream is less than minimum PNG byte length."
        );
    }

    // Throw std::domain_error if we do not have a valid PNG header.
    ByteView png_header {bytes.subspan(0, PNG_HEADER.size())};
    for (std::size_t i = 0; i < PNG_HEADER.size(); i++) {
        if (png_header[i] != PNG_HEADER[i]) {
            throw std::domain_error(
                "Provided bytestream does not have a valid PNG header."
            );
        }
    }

    try {
        std::optional<PNGParse> parse {};
        parse.value().read_bytes(bytes);
        return std::move(parse);
    } catch (std::length_error) {
        return std::nullopt;
    }
}

const std::vector<MemorySegment>& PNGParse::get_memory_segments() const {
    return m_memory_segments;
}

int PNGParse::size() const {
    return m_raw_bytes.size();
}

/**
 * Attempts to read a bytestream and fill a set of MemorySegments in m_memory_segments.
 * 
 * @throws std::length_error if any memory segment's data length exceeds the remaining bytes in the file.
 */
void PNGParse::read_bytes(ByteView bytes) {
    // Match sizes to avoid reallocations while appending
    m_raw_bytes.resize(bytes.size());

    // Copy in all bytes
    for (std::size_t i = 0; i < m_raw_bytes.size(); i++) {
        m_raw_bytes[i] = bytes[i];
    }

    // All memory segments of interest follow the PNG header.
    std::size_t pos {DATA_START_INDEX};
    try {
        while (pos < m_raw_bytes.size()) {
            MemorySegment ms {};
            ms.read_data_stream(m_raw_bytes, pos);
            pos += ms.size();
            m_memory_segments.push_back(ms);
        }
    } catch (std::length_error) {
        // This catch occurs if a memory segment reports a length longer than the bytes size.
        throw std::length_error(
            "Memory segment reported a length longer than the bytestream size. "
            "This may indicate a malformed bytestream.");
    }
}

bool PNGParse::has_png_header(ByteView bytes) {
    for (std::size_t i = 0; i < PNGParse::PNG_HEADER.size(); i++) {
        if (bytes[i] != PNG_HEADER[i]) {
            return false;
        }
    }
    return true;
}

bool PNGParse::is_valid_png_file() const {
    return m_is_valid;
}

PNGParse::operator bool() const {
    return is_valid_png_file();
}