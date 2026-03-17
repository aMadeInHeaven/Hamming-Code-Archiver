#ifndef _ARCHIVER_H_
#define _ARCHIVER_H_

#include <cstdint>
#include <fstream>
#include <vector>
#include <string>
#include "HCoder.h"

struct ArchiveHeader {
    uint32_t magic_number;
    uint32_t block_size;
};

struct FileHeader {
    uint32_t blocks;
    uint32_t block_size;
    uint32_t file_name_size;
    uint32_t end_padding;
};

const uint32_t kMagicNumber = 0x32420178;
const size_t kFileHeaderSize = sizeof(FileHeader);

class Archiver {

public:
    Archiver(std::string& archive_name, size_t block_size = 2, bool create_new = false);

    bool ExtractFiles(std::vector<std::string>& file_names); // если пустой список, то все
    bool AppendFile(std::string& file_name); // true - записали, false - не записали/не открылся и т.п.
    bool DeleteFile(std::string& file_name); // true - удалили
    bool MergeTwoArchives(std::string& arch1, std::string& arch2);
    std::vector<std::string> ListAllFiles();

private:
    std::string archive_name_;
    size_t block_size_;

    std::string CheckExtension(std::string& archive_name);
    bool ValidateArchive(const std::string& archive_name);


    uint32_t GetArchiveHeaderField(std::fstream& archive, HammingCoder& coder);
    bool GetArchiveHeader(std::fstream& archive, ArchiveHeader& header);
    void WriteArchiveHeaderField(std::fstream& archive, uint32_t field, HammingCoder& coder);
    void WriteArchiveHeader(std::fstream& archive, ArchiveHeader header);
    bool ValidateAndSkipHeader(std::fstream& archive, ArchiveHeader& header);

    
    std::string GetFileName(std::fstream& archive, uint32_t file_name_size);
    uint32_t GetFileHeaderField(std::fstream& archive, HammingCoder& coder);
    bool GetFileHeader(std::fstream& archive, FileHeader& header);
    void WriteFileHeader(std::fstream& archive, const FileHeader& header, const std::string& file_name);
    void WriteFileHeaderField(std::fstream& archive, uint32_t field, HammingCoder& coder);
    void CalculateSkip(FileHeader& header, std::fstream& archive);

    bool ReadNextFileEntry(std::fstream& archive, FileHeader& header, std::string& file_name);
    void WriteFileData(std::fstream& file, std::fstream& archive);


    bool DecodeAllFiles(std::fstream& archive);
    bool DecodeFile(std::string& file_name, std::fstream& archive);
    

   std::vector<uint8_t> ReadBytes(std::fstream& file, size_t count);   
};

#endif
