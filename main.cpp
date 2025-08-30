#include "Compressor.h"
#include "Decompressor.h"
#include <iostream>
#include <string>

/**
 * @brief Entry point for File Compression Tool
 * Parses command-line arguments and invokes compression or decompression.
 */
void printUsage() {
    std::cout << "Usage:\n"
              << "  -c <input_file> <output_file>   Compress file\n"
              << "  -d <input_file> <output_file>   Decompress file\n";
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printUsage();
        return 1;
    }
    std::string mode = argv[1];
    std::string inputFile = argv[2];
    std::string outputFile = argv[3];
    try {
        if (mode == "-c") {
            Compressor compressor;
            compressor.compress(inputFile, outputFile);
        } else if (mode == "-d") {
            Decompressor decompressor;
            decompressor.decompress(inputFile, outputFile);
        } else {
            printUsage();
            return 1;
        }
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }
    return 0;
}
