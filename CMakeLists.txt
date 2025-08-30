cmake_minimum_required(VERSION 3.10)
project(FileCompressionTool)
set(CMAKE_CXX_STANDARD 17)
add_executable(file_compress main.cpp Compressor.cpp Decompressor.cpp HuffmanTree.cpp HuffmanNode.cpp)
