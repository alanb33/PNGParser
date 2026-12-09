#ifndef MEMORY_SEGMENT_H
#define MEMORY_SEGMENT_H

#include <array>
#include <cstdint>
#include <string>
#include <span>
#include <vector>
#include "util.h"

/*
    PNG memory segment.
    All segments post-header follow the same pattern:

    4 bytes that enumerate how long the data section will be, in BE-order.
        ie. 00 00 00 1D indicates that data section will be 13 bytes.

    4 bytes that identify the type of section it is. This can be turned into
        ASCII and represents important data with the setting of bit 5.

    N bytes that contain the actual data, where N is defined as the number of
        bytes identified by the length of the data section in the first 
        enumeration.

    4 bytes that represent a CRC check.
*/
namespace {
    constexpr std::size_t SEGMENT_LENGTH {4};
}

using Segment = ByteArray<SEGMENT_LENGTH>;

class MemorySegment {
public:

    /*
        bool is_ready()

        Returns true if a full memory segment has been read. This includes
        the data length bytes, ASCII header bytes, data segment bytes, and
        CRC check bytes. Synonymous with operator bool().
    */
    bool  is_ready() const;

    /*
        std::string get_ascii_identifier()

        Returns the ASCII identifier of the memory segment read in. This will
        return, for example, "IHDR", "IDAT", "IEND", etc..
    */
    std::string get_ascii_identifier() const;

    /*
        int get_data_segment_length()

        Returns the variable data segment length. This is primarily important
        for internal calculations.
    */
    int   get_data_segment_length() const;
    
    /*
        int size()

        Returns the number of bytes in the memory segment, including the
        4 bytes for the data length segment, 4 bytes for the ASCII identifier
        segment, variable number of bytes for the data payload segment, and 4
        bytes for the CRC check segment.
    */
    int   size() const;

    const Segment          get_ascii_ident_bytes() const;
    const Segment          get_data_length_bytes() const;
    const ByteVector       get_data_segment_bytes() const;
    const Segment          get_crc_bytes() const;
    
    /*
        void read_data_stream(const std::vector<int& bytes, const int offset)

        Read in a full data stream from a given byte-set bytes. The offset
        indicates where the segment should begin from; calculations and 
        operations can continue from there to capture the individual segment.
    */
    void read_data_stream(ByteView bytes, const std::size_t offset);

    /*
        operator bool()

        Returns true if memory segment is ready for use. Synonymous with
        is_ready(); see its documentation.
    */
    explicit operator bool() const;
private:
    Segment          data_length_bytes  {};
    Segment          ascii_ident_bytes  {};
    ByteVector       data_segment_bytes {};
    Segment          crc_check_bytes    {};
    
    static constexpr int DATA_LENGTH_INDEX   {0};
    static constexpr int ASCII_IDENT_INDEX   {4};
    static constexpr int DATA_SEGMENT_INDEX  {8};
    int crc_check_index     {};

    bool has_read_data {false};
};

#endif