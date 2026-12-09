#include <stdexcept>
#include "ihdr_reader.h"

/**
 * @param seg A MemorySegment reference that should be an IHDR segment.
 * 
 * @throws std::domain_error If provided seg is not an IHDR segment
 *         (which is identified by its ASCII identifier)
 * 
 * @throws std::length_error If the provided IHDR segment is not the minimum
 *         required length (25 bytes)
 * 
 * @returns A ByteSpan containing the subspan of the data segment.
 */
const ByteVector IHDRReader::extract_data_bytes(const MemorySegment& seg) {
    // Do not operate if we are working on an IHDR
    if (seg.get_ascii_identifier() != "IHDR") {
        throw std::domain_error(
            "Provided file is not an IHDR segment."
        );
    }

    // Do not operate if the IHDR size is invalid
    if (seg.size() != IHDR_SIZE) {
        throw std::length_error(
            "Provided IHDR segment is an invalid length."
        );
    }

    // If ASCII header is present and length is correct, extract the subspan
    // that contains the data payload.

    return seg.get_data_segment_bytes();
}