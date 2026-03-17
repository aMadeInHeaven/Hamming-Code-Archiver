#include <gtest/gtest.h>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>
#include <cstdlib>

#include "HCoder.h"

TEST(HammingEncodeTest, Test1) {
    HammingCoder coder;
    std::vector<uint8_t> message = {0b10001101, 0b10101011};
    std::vector<uint8_t> result = coder.Encode(message);
    std::vector<uint8_t> answer = {0b11011000, 0b11101101, 0b10101100};
    ASSERT_EQ(result, answer);
}

TEST(HammingEncodeTest, Test2) {
    HammingCoder coder;
    std::vector<uint8_t> message = {0b01010010, 0b10010101};
    std::vector<uint8_t> result = coder.Encode(message);
    std::vector<uint8_t> answer = {0b01100101, 0b00010100, 0b11010100};
    ASSERT_EQ(result, answer);
}

TEST(HammingDecodeTest, Test1) {
    HammingCoder coder;
    std::vector<uint8_t> message = {0b10001101, 0b10101011};
    std::vector<uint8_t> result = coder.Encode(message);
    result[1] ^= 1 << 4;
    std::vector<uint8_t> answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);
}

TEST(HammingDecodeTest, Test2) {
    HammingCoder coder;
    std::vector<uint8_t> message = {0b10111011, 0b10110110, 0b10110100, 0b10111110};
    std::vector<uint8_t> result = coder.Encode(message);
    result[4] ^= 1 << 3;
    std::vector<uint8_t> answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);
}

TEST(HammingDecodeTest, Test3) {
    HammingCoder coder;
    std::vector<uint8_t> message = {0b10111011, 0b10110110, 0b10110100, 0b10111110};
    std::vector<uint8_t> result = coder.Encode(message);
    result[2] ^= 1 << 6;
    std::vector<uint8_t> answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);
}

TEST(HammingDecodeTest, Test4) {
    HammingCoder coder;
    std::vector<uint8_t> message = {0b00110000, 0b01110110, 0b10101011, 0b00100001, 0b00100000};
    std::vector<uint8_t> result = coder.Encode(message);
    result[0] ^= 1 << 4;
    std::vector<uint8_t> answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[3] ^= 1 << 1;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);
}

TEST(HammingDecodeTest, Test5) {
    HammingCoder coder;
    std::vector<uint8_t> message = {
            0b00011011, 0b10010001, 0b11111010, 0b01111111,
            0b10110001, 0b01100010, 0b01110111, 0b11110011,
            0b00010110, 0b00010101, 0b00101000, 0b00110111,
            0b01001011, 0b01000000, 0b11001011
    };
	
    std::vector<uint8_t> result = coder.Encode(message);
    result[0] ^= 1 << 4;
    std::vector<uint8_t> answer = coder.Decode(result, message.size());
    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[4] ^= 1 << 7;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[8] ^= 1 << 6;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[11] ^= 1 << 0;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[11] ^= 1 << 4;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[3] ^= 1 << 3;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[5] ^= 1 << 1;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[8] ^= 1 << 5;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[10] ^= 1 << 3;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[15] ^= 1 << 3;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);
}

TEST(HammingDecodeTest, Test6) {
    HammingCoder coder;
    std::vector<uint8_t> message = {
            0b01101011, 0b10001101, 0b11000010, 0b11100001,
            0b01011001, 0b01001011, 0b11010010, 0b10101011,
            0b10111111, 0b00110000, 0b11101010, 0b00111111,
            0b10000010, 0b11110110, 0b00101111, 0b01110000,
            0b00111110, 0b10100110, 0b00011111, 0b10100010,
            0b00100111, 0b00100111, 0b10101101, 0b00000110,
            0b10010001, 0b00110100, 0b00101110, 0b10011101,
            0b00110100, 0b10110010, 0b10110011, 0b10000000
    };
    std::vector<uint8_t> result = coder.Encode(message);
    result[0] ^= 1 << 4;
    std::vector<uint8_t> answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[33] ^= 1 << 4;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);
}

TEST(HammingDecodeTest, Test7) {
    HammingCoder coder;
    std::vector<uint8_t> message = {
            0b01011001, 0b10100100, 0b11011111, 0b01101010,
            0b11001110, 0b11100011, 0b00111001, 0b01011101
    };
    std::vector<uint8_t> result = coder.Encode(message);
    result[2] ^= 1 << 7;
    std::vector<uint8_t> answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[6] ^= 1 << 2;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);
}

TEST(HammingDecodeTest, Test8) {
    HammingCoder coder;
    std::vector<uint8_t> message = {
            232, 183, 231, 8, 217, 249, 229, 199,
            116, 100, 130, 45, 0, 12, 29, 163,
            20, 234, 139, 102, 11, 120, 35, 175,
            223, 77, 67, 189, 17, 57, 176, 157,
            69, 173, 65, 36, 108, 218, 186, 99,
            154, 231, 11, 218, 186, 116, 151, 25,
            83, 211, 86, 143, 165, 140, 207, 45,
            103, 48, 105, 166, 234, 3, 52, 50,
            140, 27, 181, 234, 177, 32, 230, 250,
            91, 5, 11, 5, 108, 70, 50, 61,
            9, 212, 104, 96, 61, 250, 25, 217,
            21, 113, 228, 185, 24, 36, 210, 219,
            81, 79, 15, 254, 241, 133, 117, 100,
            107, 183, 186, 44, 71, 121, 146, 130,
            90, 59, 154, 215, 155, 207, 73, 9,
            42, 23, 65, 117, 195, 129, 74, 163
    };
    std::vector<uint8_t> result = coder.Encode(message);
    result[110] ^= 1 << 7;
    std::vector<uint8_t> answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);

    result = coder.Encode(message);
    result[23] ^= 1 << 0;
    answer = coder.Decode(result, message.size());

    ASSERT_EQ(answer, message);
}

/////////////////////////////////////////////////////////

namespace fs = std::filesystem;

class TempDir {
public:
    explicit TempDir(const std::string& label) {
        const auto temp_root = fs::temp_directory_path();
        const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
        path_ = temp_root / ("hamarc_test_" + label + "_" + std::to_string(now));
        fs::create_directories(path_);
    }

    ~TempDir() {
        std::error_code ec;
        fs::remove_all(path_, ec);
    }

    const fs::path& Path() const { return path_; }

private:
    fs::path path_;
};

static std::string QuotePath(const fs::path& p) {
    fs::path native_path = p;
    native_path.make_preferred();
    std::string s = native_path.string();
#ifdef _WIN32
    if (s.find(' ') != std::string::npos) {
        return "\"" + s + "\"";
    }
    return s;
#else
    return "\"" + s + "\"";
#endif
}

namespace {
constexpr std::size_t kBufferSize = 1 << 20;
}  // namespace

static bool FilesEqual(const fs::path& a, const fs::path& b) {
    if (!fs::exists(a) || !fs::exists(b)) return false;
    if (fs::file_size(a) != fs::file_size(b)) return false;

    std::ifstream fa(a, std::ios::binary);
    std::ifstream fb(b, std::ios::binary);
    if (!fa || !fb) return false;

    std::vector<char> ba(kBufferSize), bb(kBufferSize);

    while (fa && fb) {
        fa.read(ba.data(), static_cast<std::streamsize>(ba.size()));
        fb.read(bb.data(), static_cast<std::streamsize>(bb.size()));
        const auto ca = fa.gcount();
        const auto cb = fb.gcount();
        if (ca != cb) return false;
        if (std::memcmp(ba.data(), bb.data(), static_cast<std::size_t>(ca)) != 0) return false;
    }
    return fa.eof() && fb.eof();
}

static fs::path WriteSampleFile(const fs::path& dir,
                                const std::string& name,
                                const std::string& contents) {
    fs::create_directories(dir);
    const fs::path file = dir / name;
    std::ofstream out(file, std::ios::binary);
    if (!out) {
        throw std::runtime_error("failed to open file for writing: " + file.string());
    }
    out.write(contents.data(), static_cast<std::streamsize>(contents.size()));
    return file;
}

TEST(HamArcCLI, CreateAndExtractAndCompare) {
    const fs::path resources_dir = fs::path(RESOURCES_DIR);
    const fs::path file1 = resources_dir / "BjarneStroustrup.jpg";
    const fs::path file2 = resources_dir / "Book.pdf";

    ASSERT_TRUE(fs::exists(file1));
    ASSERT_TRUE(fs::exists(file2));

    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_" + std::to_string(now));
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(out_dir));

    const fs::path archive = work / "archive.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file1)
            << " " << QuotePath(file2);
        std::cout << "Create command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive));
    }

    {
        const std::uintmax_t archive_size = fs::file_size(archive);
        std::fstream archive_file(archive, std::ios::in | std::ios::out | std::ios::binary);
        ASSERT_TRUE(archive_file.is_open());

        std::vector<std::pair<std::uintmax_t, int>> flipped_bits = {
            {100, 0},
            {archive_size / 2, 0},
            {archive_size - 1, 0}
        };

        for (const auto& [byte_pos, bit_pos] : flipped_bits) {
            archive_file.seekg(static_cast<std::streamoff>(byte_pos));
            char byte = 0;
            archive_file.read(&byte, 1);
            if (archive_file.gcount() != 1) continue;

            byte ^= (1 << bit_pos);

            archive_file.seekp(static_cast<std::streamoff>(byte_pos));
            archive_file.write(&byte, 1);
            archive_file.flush();
        }

        archive_file.close();
    }

    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / archive.filename());
        const int rc = std::system(cmd.str().c_str());
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    const fs::path extr1 = out_dir / file1.filename();
    const fs::path extr2 = out_dir / file2.filename();
    ASSERT_TRUE(fs::exists(extr1));
    ASSERT_TRUE(fs::exists(extr2));

    EXPECT_TRUE(FilesEqual(file1, extr1));
    EXPECT_TRUE(FilesEqual(file2, extr2));
}

TEST(HamArcCLI, AppendAndListShowsAllFiles) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_append_list_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file1 = WriteSampleFile(sample_dir, "alpha.txt", "alpha payload");
    const auto file2 = WriteSampleFile(sample_dir, "beta.bin", std::string(1500, 'B'));

    const fs::path archive = work / "append_list.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file1);
        std::cout << "Create command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive));
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --append"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file2);
        std::cout << "Append command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
    }

    const fs::path list_output = work / "list.txt";
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --list"
            << " --file=" << QuotePath(archive)
            << " > " << QuotePath(list_output);
        std::cout << "List command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
    }

    std::ifstream in(list_output);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty() && line != "OK" && 
            line.find("File name:") == std::string::npos &&
            line.find("Bytes to skip") == std::string::npos &&
            line.find("------------------------") == std::string::npos &&
            line.find("Listing") == std::string::npos &&
            line.find("Valid archive") == std::string::npos &&
            line.find("Using block_size") == std::string::npos) {
            lines.push_back(line);
        }
    }

    ASSERT_EQ(lines.size(), 2);
    EXPECT_EQ(lines[0], file1.string());
    EXPECT_EQ(lines[1], file2.string());
}

TEST(HamArcCLI, DeleteRemovesFileFromArchive) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_delete_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file1 = WriteSampleFile(sample_dir, "gamma.txt", "gamma data");
    const auto file2 = WriteSampleFile(sample_dir, "delta.txt", "delta data that stays");

    const fs::path archive = work / "delete_case.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file1)
            << " " << QuotePath(file2);
        std::cout << "Create command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive));
    }

    {
        std::ostringstream cmd1;
        cmd1 << QuotePath(hamarc)
            << " --delete"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file1);
        std::cout << "Delete command: " << cmd1.str() << std::endl;
        const int rc1 = std::system(cmd1.str().c_str());
        std::cout << "Return code: " << rc1 << std::endl;
        ASSERT_EQ(rc1, 0);
    }

    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / archive.filename());
        std::cout << "Extract command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    const auto extracted1 = out_dir / file1.filename();
    const auto extracted2 = out_dir / file2.filename();

    EXPECT_FALSE(fs::exists(extracted1));
    ASSERT_TRUE(fs::exists(extracted2));
    EXPECT_TRUE(FilesEqual(file2, extracted2));
}

TEST(HamArcCLI, ConcatenateMergesArchives) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_concatenate_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "merged_out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file1 = WriteSampleFile(sample_dir, "omega.txt", "omega content for archive one");
    const auto file2 = WriteSampleFile(sample_dir, "sigma.txt", std::string(2048, 'S'));

    const fs::path archive1 = work / "archive1.haf";
    const fs::path archive2 = work / "archive2.haf";
    const fs::path merged = work / "merged.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive1)
            << " " << QuotePath(file1);
        std::cout << "Create archive1 command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive1));
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive2)
            << " " << QuotePath(file2);
        std::cout << "Create archive2 command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive2));
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --concatenate"
            << " --file=" << QuotePath(merged)
            << " " << QuotePath(archive1)
            << " " << QuotePath(archive2);
        std::cout << "Concatenate command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(merged));
    }

    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(merged);
        std::cout << "Extract merged command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

	{
		std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --list"
            << " --file=" << QuotePath(merged);
        std::cout << "LIST: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
	}

    const auto extr1 = work / "out" / file1.filename();
    const auto extr2 = work / "out" / file2.filename();
    
    std::cout << "Looking for file 1: " << extr1 << std::endl;
    std::cout << "File 1 exists: " << fs::exists(extr1) << std::endl;
    
    std::cout << "Looking for file 2: " << extr2 << std::endl;
    std::cout << "File 2 exists: " << fs::exists(extr2) << std::endl;

    ASSERT_TRUE(fs::exists(extr1));
    ASSERT_TRUE(fs::exists(extr2));
    EXPECT_TRUE(FilesEqual(file1, extr1));
    EXPECT_TRUE(FilesEqual(file2, extr2));
}

TEST(HamArcCLI, ExtractSingleFileOnlyTargetedFileAppears) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_extract_single_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file1 = WriteSampleFile(sample_dir, "alpha_one.txt", "content that should stay untouched");
    const auto file2 = WriteSampleFile(sample_dir, "beta_long.bin", std::string(1500, 'Q'));

    const fs::path archive = work / "single_extract.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file1)
            << " " << QuotePath(file2);
        std::cout << "Create command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive));
    }

    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / archive.filename())
            << " " << QuotePath(file2);
        std::cout << "Extract single command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    EXPECT_FALSE(fs::exists(out_dir / file1.filename()));
    ASSERT_TRUE(fs::exists(out_dir / file2.filename()));
    EXPECT_TRUE(FilesEqual(file2, out_dir / file2.filename()));
}

TEST(HamArcCLI, ListEmptyArchiveOutputsNoFiles) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_list_empty_" + std::to_string(now));
    ASSERT_TRUE(fs::create_directories(work));

    const fs::path archive = work / "empty.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive);
        std::cout << "Create empty command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive));
    }

    const fs::path list_output = work / "list.txt";
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --list"
            << " --file=" << QuotePath(archive)
            << " > " << QuotePath(list_output);
        std::cout << "List command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
    }

    std::ifstream in(list_output);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty() && line != "OK" && 
            line.find("File name:") == std::string::npos &&
            line.find("Bytes to skip") == std::string::npos &&
            line.find("------------------------") == std::string::npos &&
            line.find("Listing") == std::string::npos &&
            line.find("Valid archive") == std::string::npos &&
            line.find("Using block_size") == std::string::npos) {
            lines.push_back(line);
        }
    }

    EXPECT_TRUE(lines.empty());
}

TEST(HamArcCLI, CreateArchiveWithEmptyFile) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_empty_file_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto empty_file = WriteSampleFile(sample_dir, "empty.txt", "");
    const fs::path archive = work / "empty_file.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(empty_file);
        std::cout << "Create command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive));
    }

    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / archive.filename());
        const int rc = std::system(cmd.str().c_str());
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    const auto extracted = out_dir / empty_file.filename();
    ASSERT_TRUE(fs::exists(extracted));
    EXPECT_TRUE(FilesEqual(empty_file, extracted));
    EXPECT_EQ(fs::file_size(extracted), 0);
}

TEST(HamArcCLI, CreateArchiveWithMultipleSmallFiles) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_multiple_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file1 = WriteSampleFile(sample_dir, "file1.txt", "content1");
    const auto file2 = WriteSampleFile(sample_dir, "file2.txt", "content2");
    const auto file3 = WriteSampleFile(sample_dir, "file3.txt", "content3");

    const fs::path archive = work / "multiple.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file1)
            << " " << QuotePath(file2)
            << " " << QuotePath(file3);
        std::cout << "Create command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
        ASSERT_TRUE(fs::exists(archive));
    }

    const fs::path list_output = work / "list.txt";
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --list"
            << " --file=" << QuotePath(archive)
            << " > " << QuotePath(list_output);
        std::cout << "List command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
    }

    std::ifstream in(list_output);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty() && line != "OK" && 
            line.find("File name:") == std::string::npos &&
            line.find("Bytes to skip") == std::string::npos &&
            line.find("------------------------") == std::string::npos &&
            line.find("Listing") == std::string::npos &&
            line.find("Valid archive") == std::string::npos &&
            line.find("Using block_size") == std::string::npos) {
            lines.push_back(line);
        }
    }

    ASSERT_EQ(lines.size(), 3);
}

TEST(HamArcCLI, ExtractNonExistentFileFails) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_extract_fail_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file = WriteSampleFile(sample_dir, "existing.txt", "content");
    const fs::path archive = work / "test.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file);
        std::cout << "Create command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
    }

    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / archive.filename())
            << " " << "nonexistent_file.txt";
        std::cout << "Extract command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    EXPECT_FALSE(fs::exists(out_dir / "nonexistent_file.txt"));
}

TEST(HamArcCLI, DeleteNonExistentFileFromArchive) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_delete_fail_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file = WriteSampleFile(sample_dir, "existing.txt", "content");
    const fs::path archive = work / "test.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive)
            << " " << QuotePath(file);
        std::cout << "Create command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --delete"
            << " --file=" << QuotePath(archive)
            << " " << "nonexistent_file.txt";
        std::cout << "Delete command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        std::cout << "Return code: " << rc << std::endl;
        ASSERT_EQ(rc, 0);
    }

    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / archive.filename());
        const int rc = std::system(cmd.str().c_str());
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    const auto extracted = out_dir / file.filename();
    ASSERT_TRUE(fs::exists(extracted));
    EXPECT_TRUE(FilesEqual(file, extracted));
}

TEST(HamArcCLI, CreateAndExtractWithDifferentBlockSizes) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_blocksize_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file = WriteSampleFile(sample_dir, "test.bin", std::string(1000, 'X'));
    const fs::path archive = work / "blocksize_test.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    const std::vector<int> block_sizes = {1, 2, 4, 8, 16};

    for (int block_size : block_sizes) {
        std::cout << "Testing with block size: " << block_size << std::endl;
        
        {
            std::ostringstream cmd;
            cmd << QuotePath(hamarc)
                << " --create"
                << " --file=" << QuotePath(archive)
                << " --block=" << block_size
                << " " << QuotePath(file);
            std::cout << "Create command: " << cmd.str() << std::endl;
            const int rc = std::system(cmd.str().c_str());
            std::cout << "Return code: " << rc << std::endl;
            ASSERT_EQ(rc, 0);
            ASSERT_TRUE(fs::exists(archive));
        }

        {
            const fs::path original_dir = fs::current_path();
            fs::current_path(out_dir);
            
            std::ostringstream cmd;
            cmd << QuotePath(hamarc)
                << " --extract"
                << " --file=" << QuotePath(fs::path("..") / archive.filename());
            const int rc = std::system(cmd.str().c_str());
            
            fs::current_path(original_dir);
            ASSERT_EQ(rc, 0);
        }

        const auto extracted = out_dir / file.filename();
        ASSERT_TRUE(fs::exists(extracted));
        EXPECT_TRUE(FilesEqual(file, extracted));

        fs::remove(archive);
        fs::remove(extracted);
    }
}

TEST(HamArcCLI, MergeThreeArchivesAndExtractAll) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_merge_three_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    // Создаем 3 разных файла для 3 архивов
    const auto file1 = WriteSampleFile(sample_dir, "part1.txt", "Content from archive 1");
    const auto file2 = WriteSampleFile(sample_dir, "part2.txt", "Content from archive 2 " + std::string(500, 'B'));
    const auto file3 = WriteSampleFile(sample_dir, "part3.txt", "Content from archive 3 " + std::string(300, 'C'));

    const fs::path archive1 = work / "archive1.haf";
    const fs::path archive2 = work / "archive2.haf"; 
    const fs::path archive3 = work / "archive3.haf";
    const fs::path merged12 = work / "merged12.haf";
    const fs::path merged123 = work / "merged123.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    // Создаем 3 отдельных архива
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive1)
            << " " << QuotePath(file1);
        std::cout << "Create archive1 command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive2)
            << " " << QuotePath(file2);
        std::cout << "Create archive2 command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive3)
            << " " << QuotePath(file3);
        std::cout << "Create archive3 command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Мерджим поэтапно: сначала 1+2, потом результат с 3
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --concatenate"
            << " --file=" << QuotePath(merged12)
            << " " << QuotePath(archive1)
            << " " << QuotePath(archive2);
        std::cout << "Merge 1+2 command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --concatenate"
            << " --file=" << QuotePath(merged123)
            << " " << QuotePath(merged12)
            << " " << QuotePath(archive3);
        std::cout << "Merge (1+2)+3 command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Извлекаем все файлы из финального мерджа
    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / merged123.filename());
        std::cout << "Extract merged command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    // Проверяем, что все 3 файла извлеклись корректно
    const auto extr1 = out_dir / file1.filename();
    const auto extr2 = out_dir / file2.filename();
    const auto extr3 = out_dir / file3.filename();

    ASSERT_TRUE(fs::exists(extr1));
    ASSERT_TRUE(fs::exists(extr2));
    ASSERT_TRUE(fs::exists(extr3));
    EXPECT_TRUE(FilesEqual(file1, extr1));
    EXPECT_TRUE(FilesEqual(file2, extr2));
    EXPECT_TRUE(FilesEqual(file3, extr3));
}

TEST(HamArcCLI, MergeAppendExtractSequence) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_merge_append_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file1 = WriteSampleFile(sample_dir, "base.txt", "Base content");
    const auto file2 = WriteSampleFile(sample_dir, "additional.bin", std::string(800, 'X'));
    const auto file3 = WriteSampleFile(sample_dir, "extra.txt", "Extra data");

    const fs::path archive1 = work / "archive1.haf";
    const fs::path archive2 = work / "archive2.haf";
    const fs::path merged = work / "merged.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    // Создаем 2 архива
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive1)
            << " " << QuotePath(file1);
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive2)
            << " " << QuotePath(file2);
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Мерджим их
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --concatenate"
            << " --file=" << QuotePath(merged)
            << " " << QuotePath(archive1)
            << " " << QuotePath(archive2);
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Добавляем еще один файл в мердженный архив
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --append"
            << " --file=" << QuotePath(merged)
            << " " << QuotePath(file3);
        std::cout << "Append to merged command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Извлекаем все
    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / merged.filename());
        const int rc = std::system(cmd.str().c_str());
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    // Проверяем все 3 файла
    const auto extr1 = out_dir / file1.filename();
    const auto extr2 = out_dir / file2.filename();
    const auto extr3 = out_dir / file3.filename();

    ASSERT_TRUE(fs::exists(extr1));
    ASSERT_TRUE(fs::exists(extr2));
    ASSERT_TRUE(fs::exists(extr3));
    EXPECT_TRUE(FilesEqual(file1, extr1));
    EXPECT_TRUE(FilesEqual(file2, extr2));
    EXPECT_TRUE(FilesEqual(file3, extr3));
}

TEST(HamArcCLI, MergeDeleteExtractSequence) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_merge_delete_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    const auto file1 = WriteSampleFile(sample_dir, "keep1.txt", "This file stays");
    const auto file2 = WriteSampleFile(sample_dir, "delete_me.txt", "This will be deleted");
    const auto file3 = WriteSampleFile(sample_dir, "keep2.txt", "This also stays");

    const fs::path archive1 = work / "archive1.haf";
    const fs::path archive2 = work / "archive2.haf";
    const fs::path merged = work / "merged.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    // Создаем архивы
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive1)
            << " " << QuotePath(file1)
            << " " << QuotePath(file2);
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive2)
            << " " << QuotePath(file3);
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Мерджим
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --concatenate"
            << " --file=" << QuotePath(merged)
            << " " << QuotePath(archive1)
            << " " << QuotePath(archive2);
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Удаляем файл из мердженного архива
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --delete"
            << " --file=" << QuotePath(merged)
            << " " << QuotePath(file2);
        std::cout << "Delete from merged command: " << cmd.str() << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Извлекаем
    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / merged.filename());
        const int rc = std::system(cmd.str().c_str());
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    // Проверяем - удаленный файл не должен существовать
    const auto extr1 = out_dir / file1.filename();
    const auto extr2 = out_dir / file2.filename();
    const auto extr3 = out_dir / file3.filename();

    EXPECT_TRUE(fs::exists(extr1));
    EXPECT_FALSE(fs::exists(extr2));  // Этот файл удален
    EXPECT_TRUE(fs::exists(extr3));
    EXPECT_TRUE(FilesEqual(file1, extr1));
    EXPECT_TRUE(FilesEqual(file3, extr3));
}

TEST(HamArcCLI, MergeLargeArchivesAndExtract) {
    const auto temp_root = fs::temp_directory_path();
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path work = temp_root / ("hamarc_test_merge_large_" + std::to_string(now));
    const fs::path sample_dir = work / "samples";
    const fs::path out_dir = work / "out";
    ASSERT_TRUE(fs::create_directories(sample_dir));
    ASSERT_TRUE(fs::create_directories(out_dir));

    // Создаем большие файлы для тестирования производительности
    const auto file1 = WriteSampleFile(sample_dir, "large1.bin", std::string(50000, 'A'));
    const auto file2 = WriteSampleFile(sample_dir, "large2.bin", std::string(50000, 'B'));
    
    const fs::path archive1 = work / "large1.haf";
    const fs::path archive2 = work / "large2.haf";
    const fs::path merged = work / "merged_large.haf";
    const std::string hamarc = HAMARC_EXE_PATH;

    // Создаем большие архивы
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive1)
            << " " << QuotePath(file1);
        std::cout << "Creating large archive 1..." << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --create"
            << " --file=" << QuotePath(archive2)
            << " " << QuotePath(file2);
        std::cout << "Creating large archive 2..." << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Мерджим большие архивы
    {
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --concatenate"
            << " --file=" << QuotePath(merged)
            << " " << QuotePath(archive1)
            << " " << QuotePath(archive2);
        std::cout << "Merging large archives..." << std::endl;
        const int rc = std::system(cmd.str().c_str());
        ASSERT_EQ(rc, 0);
    }

    // Извлекаем из большого мердженного архива
    {
        const fs::path original_dir = fs::current_path();
        fs::current_path(out_dir);
        
        std::ostringstream cmd;
        cmd << QuotePath(hamarc)
            << " --extract"
            << " --file=" << QuotePath(fs::path("..") / merged.filename());
        std::cout << "Extracting from merged large archive..." << std::endl;
        const int rc = std::system(cmd.str().c_str());
        
        fs::current_path(original_dir);
        ASSERT_EQ(rc, 0);
    }

    // Проверяем целостность больших файлов
    const auto extr1 = out_dir / file1.filename();
    const auto extr2 = out_dir / file2.filename();

    ASSERT_TRUE(fs::exists(extr1));
    ASSERT_TRUE(fs::exists(extr2));
    EXPECT_TRUE(FilesEqual(file1, extr1));
    EXPECT_TRUE(FilesEqual(file2, extr2));
    
    // Проверяем размеры
    EXPECT_EQ(fs::file_size(extr1), 50000);
    EXPECT_EQ(fs::file_size(extr2), 50000);
}

/////////////////////////////////////////

