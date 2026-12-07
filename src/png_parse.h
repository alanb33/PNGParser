#ifndef PNG_PARSE_H
#define PNG_PARSE_H

#include <array>
#include <vector>
#include "memory_segment.h"

class PNGParse {
public:
    static constexpr ByteArray<8> PNG_HEADER {
        0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A
    };

    static PNGParse* create(ByteView bytes);

    static bool are_idat_chunks_in_sequence(PNGParse*);
    static bool has_png_header(ByteView);

    bool is_valid_png_file() const;
    int size() const;
    const std::vector<MemorySegment>& get_memory_segments() const;
    void resequence_idat_chunks();

    explicit operator bool() const;
private:
    PNGParse() = default;
    PNGParse(const PNGParse& parse) = default;

    void read_bytes(ByteView);

    std::vector<MemorySegment> m_memory_segments {}; 
    ByteVector m_raw_bytes {};
    bool m_is_valid {false};

    static constexpr std::size_t MINIMUM_BYTES {57};
    static constexpr std::size_t DATA_START_INDEX {8};

};

#endif