#ifndef HUFFMANTREE_H
#define HUFFMANTREE_H

#include "HuffmanNode.h"
#include <unordered_map>
#include <memory>
#include <vector>

/**
 * @brief Huffman Tree for encoding/decoding
 * Handles building the tree and generating codes.
 * Time Complexity: O(n log n) for buildTree, O(n) for generateCodes.
 */
class HuffmanTree {
public:
    std::shared_ptr<HuffmanNode> root; ///< Root of the Huffman tree
    using CodeMap = std::unordered_map<unsigned char, std::string>;

    HuffmanTree();
    /// Build tree from frequency table
    void buildTree(const std::unordered_map<unsigned char, int>& freqTable);
    /// Generate codes for each character
    void generateCodes();
    /// Get the code map
    const CodeMap& getCodes() const;
    /// Rebuild tree from code map (for decompression)
    void rebuildFromCodes(const CodeMap& codeMap);
private:
    CodeMap codes;
    void generateCodesHelper(const std::shared_ptr<HuffmanNode>& node, const std::string& str);
};

#endif // HUFFMANTREE_H
