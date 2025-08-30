#include "HuffmanTree.h"
#include <queue>
#include <vector>
#include <algorithm>

HuffmanTree::HuffmanTree() : root(nullptr) {}

struct CompareNode {
    bool operator()(const std::shared_ptr<HuffmanNode>& a, const std::shared_ptr<HuffmanNode>& b) const {
        if (a->freq == b->freq)
            return a->data > b->data; // break ties by character value
        return a->freq > b->freq;
    }
};

void HuffmanTree::buildTree(const std::unordered_map<unsigned char, int>& freqTable) {
    std::priority_queue<std::shared_ptr<HuffmanNode>, std::vector<std::shared_ptr<HuffmanNode>>, CompareNode> pq;
    // Sort frequency table entries for deterministic insertion order
    std::vector<std::pair<unsigned char, int>> freqVec(freqTable.begin(), freqTable.end());
    std::sort(freqVec.begin(), freqVec.end());
    for (const auto& pair : freqVec) {
        pq.push(std::make_shared<HuffmanNode>(pair.first, pair.second));
    }
    while (pq.size() > 1) {
        auto left = pq.top(); pq.pop();
        auto right = pq.top(); pq.pop();
        auto parent = std::make_shared<HuffmanNode>(left->freq + right->freq, left, right);
        pq.push(parent);
    }
    root = pq.empty() ? nullptr : pq.top();
}

void HuffmanTree::generateCodes() {
    codes.clear();
    if (root) generateCodesHelper(root, "");
}

void HuffmanTree::generateCodesHelper(const std::shared_ptr<HuffmanNode>& node, const std::string& str) {
    if (!node->left && !node->right) {
        codes[node->data] = str.empty() ? "0" : str;
        return;
    }
    if (node->left) generateCodesHelper(node->left, str + "0");
    if (node->right) generateCodesHelper(node->right, str + "1");
}

const HuffmanTree::CodeMap& HuffmanTree::getCodes() const {
    return codes;
}

void HuffmanTree::rebuildFromCodes(const CodeMap& codeMap) {
    root = std::make_shared<HuffmanNode>(0, 0);
    for (const auto& pair : codeMap) {
        auto node = root;
        for (char bit : pair.second) {
            if (bit == '0') {
                if (!node->left) node->left = std::make_shared<HuffmanNode>(0, 0);
                node = node->left;
            } else {
                if (!node->right) node->right = std::make_shared<HuffmanNode>(0, 0);
                node = node->right;
            }
        }
        node->data = pair.first;
    }
}
