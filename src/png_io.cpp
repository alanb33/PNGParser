#include <filesystem>
#include "png_io.h"

std::vector<std::string_view> convert_args(const int argc, char* argv[]) {
    std::vector<std::string_view> args {};
    for (std::size_t i = 0; i < argc; i++) {
        args.push_back(argv[i]);
    }
    return args;
}

bool is_input_flag(std::string_view word) {
    if ((word == "--input") || word == "-i") {
        return true;
    }
    return false;
}

std::string get_filename_from_cmdline(std::vector<std::string_view>& args) {
    // Must be longer than 2 entries; 0 is always the program invocation, and
    // at least one needs to be --input or -i
    const std::size_t argc {args.size()};
    if (argc > 2) {
        for (std::size_t i = 1; i < argc; i++) {
            if (is_input_flag(args[i])) {
                if (i + 1 <= argc) {
                    return std::string(args[i + 1]);
                }
            }
        }
    }
    return "";
}

bool does_file_exist(const std::string& filename) {
    return std::filesystem::exists(filename);
}