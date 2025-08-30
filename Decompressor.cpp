#include "Decompressor.h"
#include <fstream>
#include <iostream>
#include <chrono>
#include <cstdint>

void Decompressor::decompress(const std::string& inputFile, const std::string& outputFile) {
    auto start = std::chrono::high_resolution_clock::now();
    std::ifstream in(inputFile, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open input file for reading.");
    size_t tableSize = 0;
    in.read(reinterpret_cast<char*>(&tableSize), sizeof(tableSize));
    std::unordered_map<unsigned char, int> freqTable;
    for (size_t i = 0; i < tableSize; ++i) {
        unsigned char ch;
        int freq;
        in.read(reinterpret_cast<char*>(&ch), 1);
        in.read(reinterpret_cast<char*>(&freq), sizeof(int));
        freqTable[ch] = freq;
    }
    // Read original file size
    size_t originalSize = 0;
    in.read(reinterpret_cast<char*>(&originalSize), sizeof(originalSize));
    tree.buildTree(freqTable);
    tree.generateCodes();
    const auto& codes = tree.getCodes();
    std::cout << "Huffman Codes (Decompression):\n";
    for (const auto& pair : codes) {
        if (pair.first >= 32 && pair.first <= 126)
            std::cout << "'" << static_cast<char>(pair.first) << "' : " << pair.second << std::endl;
        else
            std::cout << "0x" << std::hex << (int)pair.first << std::dec << " : " << pair.second << std::endl;
    }
    // Find where encoded data starts
    size_t dataStartPos = in.tellg();
    // Find where encoded data ends (last byte is the valid bits count)
    in.seekg(0, std::ios::end);
    size_t fileEnd = in.tellg();
    in.seekg(fileEnd - 1, std::ios::beg);
    uint8_t lastByteBits = 0;
    in.read(reinterpret_cast<char*>(&lastByteBits), 1);
    size_t dataEndPos = fileEnd - 1;
    in.seekg(dataStartPos, std::ios::beg);
    std::ofstream out(outputFile, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open output file for writing.");
    decodeData(in, out, dataStartPos, dataEndPos, lastByteBits, originalSize);
    out.close();
    auto end = std::chrono::high_resolution_clock::now();
    std::ifstream orig(outputFile, std::ios::binary | std::ios::ate);
    double ratio = orig && in ? (double)orig.tellg() / in.tellg() : 0.0;
    std::cout << "Decompression ratio: " << ratio << std::endl;
    std::cout << "Time taken: " << std::chrono::duration<double>(end - start).count() << " seconds" << std::endl;
}

void Decompressor::decodeData(std::ifstream& in, std::ofstream& out, size_t dataStartPos, size_t dataEndPos, uint8_t lastByteBits, size_t originalSize) {
    in.seekg(dataStartPos, std::ios::beg);
    std::shared_ptr<HuffmanNode> node = tree.root;
    unsigned char byte;
    size_t bytesWritten = 0;
    size_t curPos = dataStartPos;
    while (bytesWritten < originalSize && curPos < dataEndPos && in.read(reinterpret_cast<char*>(&byte), 1)) {
        int bitsToRead = 8;
        curPos++;
        if (curPos == dataEndPos) bitsToRead = lastByteBits;
        for (int i = 7; i >= 8 - bitsToRead; --i) {
            bool bit = (byte >> i) & 1;
            node = bit ? node->right : node->left;
            if (!node->left && !node->right) {
                out.write(reinterpret_cast<char*>(&node->data), 1);
                bytesWritten++;
                if (bytesWritten == originalSize) break;
                node = tree.root;
            }
        }
    }
}
