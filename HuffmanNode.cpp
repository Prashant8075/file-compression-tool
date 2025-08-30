#include "HuffmanNode.h"
#include <algorithm>

HuffmanNode::HuffmanNode(unsigned char d, int f)
    : data(d), freq(f), left(nullptr), right(nullptr) {}

HuffmanNode::HuffmanNode(int f, std::shared_ptr<HuffmanNode> l, std::shared_ptr<HuffmanNode> r)
    : data(std::min(l->data, r->data)), freq(f), left(std::move(l)), right(std::move(r)) {}
