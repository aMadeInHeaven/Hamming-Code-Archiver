#include <iostream>
#include <string>
#include <vector>
#include "Archiver.h"
#include "../lib/ArgParser.h"

const int kMaxArgLen = 256;

int CheckForUniqueFlags(std::vector<bool> flags);

int main(int argc, char** argv) {

	nargparse::ArgumentParser parser("HamArc", kMaxArgLen);

	bool create = false;
	bool list = false;
	bool extract = false;
	bool append = false;
	bool delet = false;
	bool merge = false;
	char archive_name[kMaxArgLen] = {};
	int block_size = 2;
	char pos[kMaxArgLen] = {};

    parser.AddArgument("-f", "--file", &archive_name, "AchiveName", 
                            nargparse::Nargs::kNargsRequired);
    parser.AddArgument("-b", "--block", &block_size, "Block_size", 
                            nargparse::Nargs::kNargsOptional);

    parser.AddFlag("-c", "--create", &create, "Create");
    parser.AddFlag("-l", "--list", &list, "List");  
    parser.AddFlag("-x", "--extract", &extract, "Extract");
    parser.AddFlag("-a", "--append", &append, "Append");
    parser.AddFlag("-d", "--delete", &delet, "Delete");
    parser.AddFlag("-A", "--concatenate", &merge, "Merge");

	parser.AddArgument(&pos, "FileNames", nargparse::Nargs::kNargsZeroOrMore);

	if (!parser.Parse(argc, argv)) {
		std::cout << "Fail to parse\n";
		return 1;
	}

	std::vector<bool> flags = {create, list, extract, append, delet, merge};
	if (CheckForUniqueFlags(flags) != 1) {
		std::cout << "To many flags given\n";
		return 2;
	}

	std::string name = archive_name;
	Archiver archive(name, block_size, create);

	const char* file_name;
	std::string file_name_str;
	std::vector<std::string> files;
	files.reserve(parser.GetRepeatedCount("FileNames"));
	for (int i = 0; i < parser.GetRepeatedCount("FileNames"); ++i) {
		parser.GetRepeated("FileNames", i, &file_name);
		file_name_str = file_name;
		files.push_back(file_name_str);
	}

	if (create) {
		for (int i = 0; i < files.size(); ++i) {
			archive.AppendFile(files[i]);
		}
	}

	if (list) {
		archive.ListAllFiles();
	}

	if (extract) {
		archive.ExtractFiles(files);
	}

	if (append) {
		for (int i = 0; i < files.size(); ++i) {
			archive.AppendFile(files[i]);
		}
	}

	if (delet) {
		for (int i = 0; i < files.size(); ++i) {
			archive.DeleteFile(files[i]);
		}
	}

	if (merge) {
		if (files.size() != 2) {
			std::cout << "Need 2 archives to merge";
			return 3;
		}
		archive.MergeTwoArchives(files[0], files[1]);
	}

    return 0;
}

int CheckForUniqueFlags(std::vector<bool> flags) {
	int counter = 0;

	for (int i = 0; i < flags.size(); ++i) {
		if (flags[i]) {
			++counter;
		}
	}
	return counter;
}