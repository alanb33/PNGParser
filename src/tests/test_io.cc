#include <filesystem>
#include <fstream>
#include <iostream>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "png_io.h"

using Args = std::vector<std::string_view>;

TEST(IOTestingSuite, CharConversions) {
    char arg1[] {"hello"};
    char arg2[] {"world"};
    char* argv[] {arg1, arg2};
    Args args {convert_args(2, argv)};
    ASSERT_THAT(args, ::testing::ElementsAre("hello", "world"));
}

TEST(IOTestingSuite, CmdLineHasInvalidCombo) {
    Args bad_args1 {"dummy", "hello"};
    Args bad_args2 {"dummy", "-i"};
    EXPECT_TRUE(get_filename_from_cmdline(bad_args1).empty());
    EXPECT_TRUE(get_filename_from_cmdline(bad_args2).empty());
}

TEST(IOTestingSuite, CmdLineHasValidCombo) {
    std::string_view filename {"coolfox.exe"};
    Args args_full {"dummy", "--input", filename};
    std::string returned_name_full {
        get_filename_from_cmdline(args_full)
    };
    EXPECT_EQ(returned_name_full, filename);

    Args args_short {"dummy", "-i", filename};
    std::string returned_name_short {
        get_filename_from_cmdline(args_short)
    };
    EXPECT_EQ(returned_name_short, filename);
}

TEST(IOTestingSuite, TestCStrInputFlag) {
    const char* input_good1 {"--input"};
    const char* input_good2 {"-i"};
    const char* input_bad1  {"-I"};
    const char* input_bad2  {"-INPUT"};

    EXPECT_TRUE(is_input_flag(input_good1));
    EXPECT_TRUE(is_input_flag(input_good2));
    EXPECT_FALSE(is_input_flag(input_bad1));
    EXPECT_FALSE(is_input_flag(input_bad2));
}

TEST(IOTestingsuite, TestFileExists) {
    namespace fs = std::filesystem;

    // Set up the staging folder and create the temporary file
    const fs::path staging_folder {
        fs::temp_directory_path() / "png_parser_test"
    };

    fs::create_directory(staging_folder);
    
    const fs::path temp_file_path {
        staging_folder / "temp_file"
    };

    std::ofstream out {temp_file_path};
    if (out) {
        out << "Hello world\n";
        out.close();
    }

    // Tests!
    EXPECT_TRUE(does_file_exist(temp_file_path.string()));
    fs::remove_all(staging_folder);
    EXPECT_FALSE(does_file_exist(temp_file_path.string()));
}