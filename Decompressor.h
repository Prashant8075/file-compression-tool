#ifndef DECOMPRESSOR_H
#define DECOMPRESSOR_H

#include "HuffmanTree.h"
#include <string>
#include <unordered_map>
#include <cstdint>

/**
 * @brief Handles file decompression using Huffman coding.
 * Time Complexity: O(n) for decompression and decoding.
 */
class Decompressor {
public:
    HuffmanTree tree;
    /// Decompress input file to output file
    void decompress(const std::string& inputFile, const std::string& outputFile);
private:
    /// Decode file data using Huffman tree and bit buffer
    void decodeData(std::ifstream& in, std::ofstream& out, size_t dataStartPos, size_t dataEndPos, uint8_t lastByteBits, size_t originalSize);
};

#endif // DECOMPRESSOR_H
