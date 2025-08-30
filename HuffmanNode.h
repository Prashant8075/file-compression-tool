#ifndef HUFFMANNODE_H
#define HUFFMANNODE_H

#include <memory>
/**
 * @brief Node for Huffman Tree
 * Represents a character, its frequency, and child nodes.
 * Time Complexity: O(1) for construction.
 */
class HuffmanNode {
public:
    unsigned char data; ///< Character data (byte)
    int freq; ///< Frequency of the character
    std::shared_ptr<HuffmanNode> left; ///< Left child
    std::shared_ptr<HuffmanNode> right; ///< Right child

    /// Constructor
    HuffmanNode(unsigned char d, int f);
    /// Constructor for internal nodes
    HuffmanNode(int f, std::shared_ptr<HuffmanNode> l, std::shared_ptr<HuffmanNode> r);
    /// Default destructor
    ~HuffmanNode() = default;
};

#endif // HUFFMANNODE_H
