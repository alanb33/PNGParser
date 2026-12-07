#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include "png_io.h"
#include "png_parse.h"
#include "util.h"

int main(int argc, char* argv[]) {
    
    std::vector<std::string_view> args {convert_args(argc, argv)};
    std::string filename {get_filename_from_cmdline(args)};
    if (filename.empty()) {
        std::cout << "Failed to parse filename.\n"
            << "Usage: --input <filename>/-i <filename>\n";
        return 1;
    }
    if (!does_file_exist(filename)) {
        std::cout << "Filename " << filename << " not found.\n";
        return 1;
    }

    std::cout << "Found file " << filename << "!\n\n";
    std::ifstream in {filename, std::ios::binary};
    if (!in.is_open()) {
        std::cout << "Could not open file.\n";
        return 1;
    }

    ByteVector bytes {};
    while (in.good()) {
        bytes.push_back(in.get());
        if (in.peek() == std::char_traits<char>::eof()) {
            break;
        }
    }
    in.close();

    PNGParse* parse {};
    try {
        parse = PNGParse::create(bytes);
    } catch (std::domain_error) {
        std::cout << "Input file is not a valid PNG.\n";
        return 1;
    } catch (std::length_error) {
        std::cout << "PNG file does not have the minimum length required"
                     " to be valid.";
        return 1;
    }

    if (!parse) {
        std::cout << "An error occured while reading the data; the data"
                     " length segment was longer than the remaining "
                     " bytestream. This may indicate a corrupt PNG.\n";
        return 1;
    }

    const std::vector<MemorySegment>& segments = parse->get_memory_segments();
    std::cout << "Read " << parse->get_memory_segments().size() << " sections "
        << " from file:\n";
    for (MemorySegment segment: segments) {
        std::cout << segment.get_ascii_identifier()
            << " with a data length of " << segment.size()
            << " bytes.\n";
    }

    return 0;
}