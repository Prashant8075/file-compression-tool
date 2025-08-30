#include "Compressor.h"
#include <fstream>
#include <vector>
#include <chrono>
#include <iostream>
#include <cstdint>

std::unordered_map<unsigned char, int> Compressor::buildFrequencyTable(const std::string& inputFile) {
    std::unordered_map<unsigned char, int> freqTable;
    std::ifstream in(inputFile, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open input file for reading.");
    unsigned char ch;
    while (in.read(reinterpret_cast<char*>(&ch), 1)) {
        freqTable[ch]++;
    }
    return freqTable;
}

void Compressor::encodeData(const std::string& inputFile, std::ofstream& out, const HuffmanTree::CodeMap& codes, uint8_t& lastByteBits) {
    std::ifstream in(inputFile, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open input file for encoding.");
    uint8_t bitBuffer = 0;
    int bitCount = 0;
    unsigned char ch;
    while (in.read(reinterpret_cast<char*>(&ch), 1)) {
        const std::string& code = codes.at(ch);
        for (char bit : code) {
            bitBuffer = (bitBuffer << 1) | (bit == '1');
            bitCount++;
            if (bitCount == 8) {
                out.write(reinterpret_cast<char*>(&bitBuffer), 1);
                bitBuffer = 0;
                bitCount = 0;
            }
        }
    }
    lastByteBits = (bitCount == 0) ? 8 : bitCount;
    if (bitCount > 0) {
        bitBuffer <<= (8 - bitCount); // pad remaining bits with 0s
        out.write(reinterpret_cast<char*>(&bitBuffer), 1);
    }
}

void Compressor::compress(const std::string& inputFile, const std::string& outputFile) {
    auto start = std::chrono::high_resolution_clock::now();
    auto freqTable = buildFrequencyTable(inputFile);
    tree.buildTree(freqTable);
    tree.generateCodes();
    const auto& codes = tree.getCodes();
    std::cout << "Huffman Codes (Compression):\n";
    for (const auto& pair : codes) {
        if (pair.first >= 32 && pair.first <= 126)
            std::cout << "'" << static_cast<char>(pair.first) << "' : " << pair.second << std::endl;
        else
            std::cout << "0x" << std::hex << (int)pair.first << std::dec << " : " << pair.second << std::endl;
    }
    std::ofstream out(outputFile, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open output file for writing.");
    // Write frequency table size
    size_t tableSize = freqTable.size();
    out.write(reinterpret_cast<const char*>(&tableSize), sizeof(tableSize));
    // Write frequency table
    for (const auto& pair : freqTable) {
        out.write(reinterpret_cast<const char*>(&pair.first), 1);
        out.write(reinterpret_cast<const char*>(&pair.second), sizeof(int));
    }
    // Write original file size
    std::ifstream orig(inputFile, std::ios::binary | std::ios::ate);
    size_t originalSize = orig.tellg();
    out.write(reinterpret_cast<const char*>(&originalSize), sizeof(originalSize));
    orig.close();
    // Write encoded data and remember how many bits are valid in the last byte
    uint8_t lastByteBits = 0;
    std::streampos dataStart = out.tellp();
    encodeData(inputFile, out, codes, lastByteBits);
    // Write the number of valid bits in the last byte (after encoded data)
    out.write(reinterpret_cast<const char*>(&lastByteBits), 1);
    out.close();
    auto end = std::chrono::high_resolution_clock::now();
    std::ifstream orig2(inputFile, std::ios::binary | std::ios::ate);
    std::ifstream comp(outputFile, std::ios::binary | std::ios::ate);
    double ratio = orig2 && comp && orig2.tellg() ? (double)comp.tellg() / orig2.tellg() : 0.0;
    std::cout << "Compression ratio: " << ratio << std::endl;
    std::cout << "Time taken: " << std::chrono::duration<double>(end - start).count() << " seconds" << std::endl;
}
