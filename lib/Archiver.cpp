#include <cstdint>
#include <fstream>
#include <vector>
#include <iostream>
#include <ios>
#include <filesystem>
#include <string>

#include "Archiver.h"
#include "HCoder.h"

std::vector<uint8_t> Archiver::ReadBytes(std::fstream& file, size_t count) {
    std::vector<uint8_t> bytes;
    bytes.reserve(count);
    
    char byte;
    for (size_t i = 0; i < count && file.get(byte); ++i) {
        bytes.push_back(static_cast<uint8_t>(byte));
    }
    
    return bytes;
}

Archiver::Archiver(std::string& archive_name, size_t block_size, bool create_new) :
    block_size_(block_size)
{

    if (create_new) {
        archive_name_ = CheckExtension(archive_name);
    } else {
        archive_name_ = archive_name;
        if (!ValidateArchive(archive_name_)) {
            std::cout << "Not a .haf archive" << std::endl;
            return;
        }
    }

    if (create_new) {
        if (!std::filesystem::exists(archive_name_)) {
            std::fstream archiver(archive_name_, std::ios::binary | std::ios::out);
            if (!archiver.is_open()) {
                std::cerr << "Can't open " << archive_name_ << std::endl;
                return;
            }
            ArchiveHeader header;
            header.magic_number = kMagicNumber;
            header.block_size = block_size_;
            WriteArchiveHeader(archiver, header);
            archiver.close();

            std::cout << "Created new archive: " << archive_name_ << std::endl;
        }
    } else {
        if (std::filesystem::exists(archive_name_)) {
            std::fstream archiver(archive_name_, std::ios::binary | std::ios::in);
            if (!archiver.is_open()) {
                std::cerr << "Can't open " << archive_name_ << std::endl;
                return;
            }

            ArchiveHeader header;
            if (GetArchiveHeader(archiver, header)) {
                block_size_ = header.block_size;
                std::cout << "Using block_size from archive: " << block_size_ << std::endl;
            } else {
                std::cout << "Warning: Failed to read archive header, using default block_size: " << block_size_ << std::endl;
            }
            archiver.close();
        }
    }

    if (block_size <= 0) {
        block_size_ = 2;
    }
}

std::string Archiver::CheckExtension(std::string& archive_name) {
    namespace fs = std::filesystem;
    fs::path file_path(archive_name);
    
    if (file_path.extension() != ".haf") {
        file_path.replace_extension(".haf");
        std::cout << "Note: Archive name changed to " << file_path.string() << std::endl;
    }
    
    return file_path.string();
}

bool Archiver::ValidateArchive(const std::string& archive_name) {
    namespace fs = std::filesystem;
    fs::path file_path(archive_name);
    
    if (file_path.extension() != ".haf") {
        std::cerr << "Error: Archive must have .haf extension" << std::endl;
        return false;
    }

    if (fs::exists(file_path)) {
        std::fstream file(archive_name, std::ios::binary | std::ios::in);
        if (!file.is_open()) return false;

        ArchiveHeader header;
        if (!GetArchiveHeader(file, header)) {
            std::cout << "Failed to read archive header\n";
            file.close();
            return false;
        }
        file.close();
        if (header.magic_number != kMagicNumber) {
            std::cerr << "Error: Not a valid HAF archive. Wrong magic number = " << header.magic_number << std::endl;
            return false;
        }

        std::cout << "Valid archive with block size = " << header.block_size << std::endl;
    } else {
        std::cout << "File doesn't exist\n";
        return false;
    }
    
    return true;
}

uint32_t Archiver::GetArchiveHeaderField(std::fstream& archive, HammingCoder& coder) {
    std::vector<uint8_t> encoded;
    std::vector<uint8_t> decoded;
    uint32_t value = 0;
    for (int i = 0; i < 4; ++i) {
        encoded.push_back(archive.get());
        if (archive.eof()) break;
        encoded.push_back(archive.get());
        if (archive.eof()) break;
        decoded = coder.Decode(encoded, 1);
        value <<= 8;
        value |= decoded[0];
        encoded.clear();
    }

    return value;
}

bool Archiver::GetArchiveHeader(std::fstream& archive, ArchiveHeader& header) {
    HammingCoder coder;

    std::streampos start_pos = archive.tellg();

    header.magic_number = GetArchiveHeaderField(archive, coder);
    header.block_size = GetArchiveHeaderField(archive, coder);

    if (archive.fail()) {
        archive.clear();
        archive.seekg(start_pos);
        return false;
    }

    return true;
}

void Archiver::WriteArchiveHeaderField(std::fstream& archive, uint32_t field, HammingCoder& coder) {
    std::vector<uint8_t> encoded;
    uint8_t byte = 0;
    for (int i = 3; i >= 0; --i) {
        byte = (field >> (i * 8)) & 0xFF;
        encoded = coder.Encode({byte});
        for (uint8_t b : encoded) {
            archive << b;
        }
    }
}

void Archiver::WriteArchiveHeader(std::fstream& archive, ArchiveHeader header) {
    HammingCoder coder;
    WriteArchiveHeaderField(archive, header.magic_number, coder);
    WriteArchiveHeaderField(archive, header.block_size, coder);
}

void Archiver::WriteFileHeaderField(std::fstream& archive, uint32_t field, HammingCoder& coder) {
    std::vector<uint8_t> encoded;
    uint8_t byte = 0;
    for (int i = 3; i >= 0; --i) {
        byte = (field >> (i * 8)) & 0xFF;
        encoded = coder.Encode({byte});
        for (uint8_t b : encoded) {
            archive << b;
        }
    }
}

uint32_t Archiver::GetFileHeaderField(std::fstream& archive, HammingCoder& coder) {
    std::vector<uint8_t> encoded;
    std::vector<uint8_t> decoded;
    uint32_t value = 0;
    for (int i = 0; i < 4; ++i) {

        encoded.push_back(archive.get());
        if (archive.eof()) break;
        encoded.push_back(archive.get());
        if (archive.eof()) break;
        decoded = coder.Decode(encoded, 1);
        value <<= 8;
        value += decoded[0];
        encoded.clear();
    }

    return value;
}

void Archiver::WriteFileHeader(std::fstream& archive, 
                           const FileHeader& header,
                           const std::string& file_name) {
    HammingCoder coder;
    WriteFileHeaderField(archive, header.blocks, coder);
    WriteFileHeaderField(archive, header.block_size, coder);
    WriteFileHeaderField(archive, header.file_name_size, coder);
    WriteFileHeaderField(archive, header.end_padding, coder);
    
    std::vector<uint8_t> encoded;

    uint8_t byte = 0;
    for (int i = 0; i < file_name.length(); ++i) {
        byte = file_name[i];
        encoded = coder.Encode({byte});
        for (uint8_t b : encoded) {
            archive << b;
        }
    }
}

void Archiver::WriteFileData(std::fstream& file, std::fstream& archive) {
    HammingCoder coder;
    std::vector<uint8_t> bytes;
    std::vector<uint8_t> encoded;
    char byte = 0;        
    while (!file.eof() && file.peek() != -1) {
        for (int i = 0; i < block_size_; ++i) {
            if (file.eof()) break;

            byte = file.get();
            //std::cout << "BYTE = " << byte << std::endl;
            bytes.push_back(byte);
            if (file.peek() == -1) {
                break;
            }
        }

        while (bytes.size() != block_size_) {
            bytes.push_back(0);
        }

        encoded = coder.Encode(bytes);
        for (uint8_t b : encoded) {
            archive << b;
        }

        bytes.clear();
    }
    
}

bool Archiver::AppendFile(std::string& file_name) {
    std::fstream archive(archive_name_, std::ios::binary | std::ios::app);
    if (!archive.is_open()) {
        std::cout << "Can't open archive file\n";
        return false;
    }

    std::fstream file(file_name, std::ios::binary | std::ios::in);
    if (!file.is_open()) {
        std::cout << "Can't open given file\n";
        return false;
    }

    file.seekg(0, std::ios::end);
    size_t file_size = file.tellg();
    file.seekg(0, std::ios::beg);

    size_t full_encoded_blocks = file_size / block_size_;
    size_t last_block = file_size % block_size_;
    size_t padding = (last_block == 0) ? 0 : block_size_ - last_block;

    FileHeader header;
    header.blocks = full_encoded_blocks + ((last_block == 0) ? 0 : 1);
    header.block_size = block_size_;
    header.file_name_size = file_name.length();
    header.end_padding = padding;

    // std::cout << header.blocks << std::endl;
    // std::cout << header.block_size << std::endl;
    // std::cout << header.file_name_size << std::endl;
    // std::cout << header.end_padding << std::endl;

    WriteFileHeader(archive, header, file_name);
    WriteFileData(file, archive);


    // archive.seekg(0, std::ios::end);
    // std::cout << "GOOOOL = " << archive.tellg();
    // archive.seekg(0, std::ios::beg);

    archive.close();
    file.close();
    return true;
}

bool Archiver::GetFileHeader(std::fstream& archive, FileHeader& header) {
    HammingCoder coder;
    header.blocks = GetFileHeaderField(archive, coder);
    header.block_size = GetFileHeaderField(archive, coder);
    header.file_name_size = GetFileHeaderField(archive, coder);
    header.end_padding = GetFileHeaderField(archive, coder);

    return true;
}

std::string Archiver::GetFileName(std::fstream& archive, uint32_t file_name_size) {
    HammingCoder coder;
    std::string file_name;
    std::vector<uint8_t> encoded;
    std::vector<uint8_t> decoded;

    for (int i = 0; i < file_name_size; ++i) {
        encoded.push_back(archive.get());
        encoded.push_back(archive.get());
        decoded = coder.Decode(encoded, 1);
        file_name += decoded[0];
        encoded.clear();
    }

    return file_name;
}

// Прочитав хедер + имя переходим к следующему
void Archiver::CalculateSkip(FileHeader& header, std::fstream& archive) {
    HammingCoder coder;
    // std::cout << header.block_size << std::endl;
    // std::cout << header.blocks << std::endl;
    // std::cout << header.end_padding << std::endl;
    // std::cout << header.file_name_size << std::endl;

    size_t blocks_bytes = header.blocks * coder.GetEncodedSize(header.block_size);
    archive.seekg(blocks_bytes, std::ios::cur);
}

bool Archiver::ValidateAndSkipHeader(std::fstream& archive, ArchiveHeader& header) {
    if (archive.tellg() == 0) {
        if (!GetArchiveHeader(archive, header) || header.magic_number != kMagicNumber) {
            return false;
        }
    }
    return true;
}

bool Archiver::ReadNextFileEntry(std::fstream& archive, FileHeader& header, std::string& file_name) {
    if (archive.peek() == -1) return false;
    if (!GetFileHeader(archive, header)) return false;
    //std::cout << "ReadNext = " << header.block_size << std::endl;
    file_name = GetFileName(archive, header.file_name_size);
    //std::cout << "Get new name = " << file_name << '\n';
    return true;
}

std::vector<std::string> Archiver::ListAllFiles() {
    std::vector<std::string> list_of_files;
    
    std::fstream archive(archive_name_, std::ios::binary | std::ios::in);
    if (!archive.is_open()) {
        std::cout << "Can't open archive file\n";
        return {};
    }

    ArchiveHeader archive_header;
    //std::cout << "pos = " << archive.tellg() << '\n';
    if (!ValidateAndSkipHeader(archive, archive_header)) {
        std::cout << "Invalid header or there no one\n";
        return {};
    }
    //std::cout << "pos = " << archive.tellg() << '\n';
    std::cout << "\nListing " << archive_name_ << '\n';
    FileHeader header;
    std::string file_name;
    while (ReadNextFileEntry(archive, header, file_name)) {
        std::cout << file_name << std::endl;
        list_of_files.push_back(file_name);
        //std::cout << "pos = " << archive.tellg() << '\n'; 
        CalculateSkip(header, archive);
        //std::cout << "pos = " << archive.tellg() << '\n';
        if (archive.peek() == -1) break;
    }

    archive.close();
    return list_of_files;
}

bool Archiver::DecodeAllFiles(std::fstream& archive) {
    std::vector<std::string> list_of_files = ListAllFiles();
    for (std::string& file_name: list_of_files) {
        if (!DecodeFile(file_name, archive)) return false;
    }

    return true;
}

bool Archiver::DecodeFile(std::string& file_name, std::fstream& archive) {
    namespace fs = std::filesystem;
    bool file_found = false;
    fs::path archive_path(archive_name_);
    fs::path archive_dir = archive_path.parent_path();

    fs::path output_dir = archive_dir / "out";
    fs::create_directories(output_dir); 
    fs::path output_path = output_dir / fs::path(file_name).filename().string();
    std::fstream output(output_path, std::ios::binary | std::ios::out);
    if (!output.is_open()) {
        std::cout << "Can't open archive file\n";
        return false;
    }

    ArchiveHeader archive_header;
    if (!ValidateAndSkipHeader(archive, archive_header)) {
        std::cout << "Invalid header or there no one\n";
        return false;
    }
    
    FileHeader header;
    std::string cur_file;
    std::vector<uint8_t> file_data;
    std::vector<uint8_t> decoded;

    HammingCoder coder;
    uint32_t encoded_block_bytes = 0;

    while (ReadNextFileEntry(archive, header, cur_file)) {

        if (file_name == cur_file) {
            encoded_block_bytes = coder.GetEncodedSize(block_size_);
            for (int block_number = 0; block_number < header.blocks; ++block_number) {
                
                file_data = ReadBytes(archive, encoded_block_bytes);
                
                if (file_data.size() != encoded_block_bytes) {
                    std::cout << "Failed to read block " << block_number << std::endl;
                    output.close();
                    archive.close();
                    return false;
                }
                
                decoded = coder.Decode(file_data, block_size_);
                if (block_number == header.blocks - 1 && header.end_padding > 0) {
                    decoded.resize(decoded.size() - header.end_padding);
                    std::cout << "Removed " << header.end_padding << " padding bits from last block" << std::endl;
                }

                for (uint8_t b : decoded) {
                    output << b;
                }
            }
            file_found = true;
            break;
        }
        
        CalculateSkip(header, archive);

        if (archive.peek() == -1) break;
    }

    output.close();

    if (!file_found) {
        std::cout << "File '" << file_name << "' not found in archive" << std::endl;
        fs::remove(output_path);
        return false;
    }

    return true;
}

bool Archiver::ExtractFiles(std::vector<std::string>& file_names) {
    std::fstream archive(archive_name_, std::ios::binary | std::ios::in);
    if (!archive.is_open()) {
        std::cout << "Can't open archive file\n";
        return false;
    }

    ArchiveHeader archive_header;
    if (!ValidateAndSkipHeader(archive, archive_header)) {
        std::cout << "Invalid header or there no one\n";
        return false;
    }

    if (file_names.size() == 0) {
        DecodeAllFiles(archive);
        archive.close();
        return true;
    }

    for (std::string& file : file_names) {
        if (DecodeFile(file, archive)) {
            std::cout << "Success decoded: " << file << std::endl;
        } else {
            std::cout << "Failed to decode: " << file << std::endl;
        }
    }

    archive.close();
    return true;
}

bool Archiver::MergeTwoArchives(std::string& arch1, std::string& arch2) {

    if (!std::filesystem::exists(arch1) || !std::filesystem::exists(arch2)) {
        std::cout << "Error: One or both archives don't exist" << std::endl;
        return false;
    }

    std::fstream archive1(arch1, std::ios::binary | std::ios::in);
    if (!archive1.is_open()) {
        std::cout << "Can't open archive1 file\n";
        return false;
    }

    std::fstream archive2(arch2, std::ios::binary | std::ios::in);
    if (!archive2.is_open()) {
        std::cout << "Can't open archive2 file\n";
        return false;
    }

    ArchiveHeader header1, header2;

    if (!ValidateAndSkipHeader(archive1, header1) || !ValidateAndSkipHeader(archive2, header2)) {
        std::cout << "Incorrect archives\n";
        archive1.close();
        archive2.close();
        return false;
    }

    if (header1.block_size != header2.block_size) {
        std::cout << "Different block sizes\n";
        std::cout << "1 archive block size = " << header1.block_size << std::endl;
        std::cout << "2 archive block size = " << header2.block_size << std::endl;
        archive1.close();
        archive2.close();
        return false;
    }

    std::fstream archive3(archive_name_, std::ios::binary | std::ios::out);
    if (!archive3.is_open()) {
        std::cout << "Can't open archive3 file\n";
        return false;
    }

    WriteArchiveHeader(archive3, header1);

    char byte = 0;
    while (archive1.get(byte)) {
        archive3.put(byte);
    }
    std::cout << "Write 1 archive to new one\n";
    while (archive2.get(byte)) {
        archive3.put(byte);
    }
    std::cout << "Write 2 archive to new one\n";

    archive1.close();
    archive2.close();
    archive3.close();

    std::cout << "Close everything\n";
    return true;
}

bool Archiver::DeleteFile(std::string& file_name) {
    std::fstream archive(archive_name_, std::ios::binary | std::ios::in);
    if (!archive.is_open()) {
        std::cout << "Can't open archive file\n";
        return false;
    }

    std::string temp_filename = "temp.haf";

    std::fstream temp_file(temp_filename, std::ios::binary | std::ios::out);
    if (!temp_file.is_open()) {
        std::cout << "Can't open temp file";
        archive.close();
        return false;
    }

    ArchiveHeader archive_header;
    if (!ValidateAndSkipHeader(archive, archive_header)) {
        std::cout << "Invalid header or there no one\n";
        return false;
    }
    WriteArchiveHeader(temp_file, archive_header);

    HammingCoder coder;

    FileHeader header;
    std::string cur_file;
    size_t backup = 0;
    char byte = 0;
    size_t bytes_to_rewrite = 0;

    while (ReadNextFileEntry(archive, header, cur_file)) {
        
        if (cur_file == file_name) {
            CalculateSkip(header, archive);
            if (archive.peek() == -1) break;
            continue;
        }
        backup = kFileHeaderSize * 2 + header.file_name_size * 2;
        archive.seekg(-backup, std::ios::cur);

        bytes_to_rewrite = backup + 
            header.blocks * coder.GetEncodedSize(header.block_size);
        
        for(int i = 0; i < bytes_to_rewrite && archive.get(byte); ++i) {
            temp_file.put(byte);
        }

        if (archive.peek() == -1) break;
    }

    archive.close();
    temp_file.close();

    std::filesystem::rename(temp_filename, archive_name_);

    return true;

}