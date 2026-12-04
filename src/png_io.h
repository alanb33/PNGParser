#ifndef IO_H
#define IO_H

#include <string_view>
#include <vector>

std::vector<std::string_view> convert_args(const int argc, char* argv[]);
bool does_file_exist(const std::string& filename);
std::string get_filename_from_cmdline(std::vector<std::string_view>& args);
bool is_input_flag(std::string_view word);

#endif