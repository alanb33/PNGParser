/**
 * synthetic_data_writer.cpp
 * 
 * Currently a hardcoded tool that will assemble code-based bytestreams into
 * a proper file. It does accept ByteViews but there's no way to modify which
 * ByteView is in use after compilation. No tests are planned for this tool
 * since it's a utility to assist with testing in the first place.
 */

#include <filesystem>
#include <fstream>
#include "tests/test_helpers.h"
#include "util.h"

void write_synthetic_data(ByteView bytes) {
    namespace fs = std::filesystem;

    // Set up the staging folder and create the temporary file
    const fs::path staging_folder {
        fs::temp_directory_path() / "png_parser_synthetic_data_writer"
    };

    fs::create_directory(staging_folder);
    
    const fs::path temp_file_path {
        staging_folder / "synthetic_data.png"
    };

    std::ofstream out {temp_file_path, std::ios_base::binary};
    if (out) {
        for (auto byte: bytes) {
            out << byte;
        }
        out.close();
    }
}

int main() {
    write_synthetic_data(TestHelpers::synthetic_double_idat);
    return 0;
}
