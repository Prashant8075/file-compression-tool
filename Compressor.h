#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include "HuffmanTree.h"
#include <string>
#include <unordered_map>
#include <cstdint>

/**
 * @brief Handles file compression using Huffman coding.
 * Time Complexity: O(n log n) for compression, O(n) for encoding.
 */
class Compressor {
public:
    HuffmanTree tree;
    /// Compress input file to output file
    void compress(const std::string& inputFile, const std::string& outputFile);
private:
    /// Build frequency table from file
    std::unordered_map<unsigned char, int> buildFrequencyTable(const std::string& inputFile);
    /// Encode file data using Huffman codes and bit buffer
    void encodeData(const std::string& inputFile, std::ofstream& out, const HuffmanTree::CodeMap& codes, uint8_t& lastByteBits);
};

#endif // COMPRESSOR_H
