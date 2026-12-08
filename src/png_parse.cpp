#include <stdexcept>
#include <set>
#include <utility>
#include "memory_segment.h"
#include "png_parse.h"
#include "util.h"

/**
 * Creates a valid PNG Parse. Has a number of throws if the file is in an
 * invalid state.
 * 
 * @throws std::length_error if the bytestream is not a valid length (a valid
 *         PNG file is a minimum of 57 bytes.)
 * 
 * @throws std::domain_error if the bytestream does not have a valid PNG 
 *         header.
 * 
 * @returns A pointer to a PNGParse object if the bytestream is fully parsed
 *          into a valid state.
 * 
 * @returns A null pointer if there is an std::out_of_range error when trying
 *          to read the bytes, which indicates that the data length segment
 *          stated a data length that was longer than the rest of the
 *          bytestream.
 */

/**
 * @returns true if IDAT chunks are already in sequence, false otherwise.
 * 
 * Will also return false if the input is invalid or if there are no IDAT
 * chunks present.
 */
bool PNGParse::are_idat_chunks_in_sequence(PNGParse* parse) {
    if (!parse) {
        return false;
    }

    const std::vector<MemorySegment>& segments {parse->get_memory_segments()};
    std::size_t idat_count {0};
    bool contiguous {false};

    for (std::size_t i = 1; i < segments.size() - 1; i++) {
        // Start at 1 to skip IHDR chunk and end before final chunk since that
        // should be IEND
        if (segments[i].get_ascii_identifier() == "IDAT") {
            if (idat_count == 0) {
                // First IDAT; mark contiguous
                contiguous = true;
                idat_count++;
            } else if (idat_count > 0 && !contiguous) {
                // IDAT count is incremented, but we encountered another
                // chunk before this IDAT
                return false;
            }
        } else {
            if (idat_count > 0 && contiguous) {
                contiguous = false;
            }
        }
    }

    if (idat_count == 0) {
        return false;
    }
    return true;
}

PNGParse* PNGParse::create(ByteView bytes) {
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

    PNGParse* parse {new PNGParse {}};
    try {
        parse->read_bytes(bytes);
    } catch (std::out_of_range) {
        delete parse;
        parse = nullptr;
    }
    return parse;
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
 * @throws std::out_of_range if any memory segment's data length exceeds the remaining bytes in the file.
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
    } catch (std::out_of_range) {
        // This catch occurs if a memory segment reports a length longer than the bytes size.
        throw std::out_of_range(
            "Memory segment reported a length longer than the bytestream size. "
            "This may indicate a malformed bytestream.");
    }
}

/**
 * Resequences the existing IDAT chunks in the parse it is invoked on so they
 * are contiguous if they are not already.
 * 
 * Does not have a meaningful effect with less than 2 segments.
 */
void PNGParse::resequence_idat_chunks() {
    // First, are the IDAT chunks contiguous?

    bool contiguous {PNGParse::are_idat_chunks_in_sequence(this)};
    if (contiguous) {
        // No work to be done
        return;
    }

    // First, identify the positions of each IDAT chunk.
    // TODO: Can we gather this into the same loop that determines contiguity?

    std::set<std::size_t> idat_chunk_set {};
    const std::vector<MemorySegment>& mem_segs {get_memory_segments()};

    for (std::size_t i = 1; i < mem_segs.size() - 1; i++) {
        const MemorySegment& segment {mem_segs[i]};
        if (segment.get_ascii_identifier() == "IDAT") {
            idat_chunk_set.insert(i);
        }
    }

    // Now we have a set of non-contiguous indicies. They need to be swapped
    // to be next to each other.

    std::size_t current_idat {0};
    auto begin {idat_chunk_set.begin()};
    auto end {idat_chunk_set.end()};
    for (auto i {begin}; i != end; i++) {
        current_idat = *i;
        if (std::next(i) != end) {
            std::size_t next {*std::next(i)};
            if (next == *i + 1) {
                // The next one is already adjacent
                continue;
            } else {
                // The next one is not adjacent, so swap it into place.
                MemorySegment original {m_memory_segments[current_idat + 1]};
                m_memory_segments[current_idat + 1] 
                    = std::move(m_memory_segments[next]);
                m_memory_segments[next] = std::move(original);
                idat_chunk_set.erase(next);
                idat_chunk_set.insert(current_idat + 1);
            }
        }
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