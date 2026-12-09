#ifndef IHDR_READER_H
#define IHDR_READER_H

#include "memory_segment.h"
#include "util.h"

class IHDRReader {
public:
    static const ByteVector extract_data_bytes(const MemorySegment&);

    static constexpr std::size_t IHDR_SIZE {25};
};

#endif