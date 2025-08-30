# File Compression Tool

A cross-platform C++17 command-line tool for efficient file compression and decompression using Huffman Coding.

## Features

- Lossless compression and decompression (text and binary files)
- Handles large files efficiently
- Clean OOP design (HuffmanNode, HuffmanTree, Compressor, Decompressor)
- Command-line interface
- Compression ratio and timing output
- Cross-platform (Windows, Linux, macOS)

## Build Instructions

### Using g++

```
g++ -std=c++17 -O2 -o file_compress main.cpp Compressor.cpp Decompressor.cpp HuffmanTree.cpp HuffmanNode.cpp
```

### Using CMake

1. Create `CMakeLists.txt` (see below)
2. Run:

```
mkdir build && cd build
cmake ..
make
```

## Usage

```
file_compress -c <input_file> <output_file>   # Compress
file_compress -d <input_file> <output_file>   # Decompress
```

## Example

```
file_compress -c sample.txt sample.huff
file_compress -d sample.huff sample_out.txt
```

## Flowcharts

### Compression

```
Start -> Read input file -> Build frequency table -> Build Huffman tree -> Generate Huffman codes -> Encode file data -> Write compressed file -> End
```

### Decompression

```
Start -> Read compressed file -> Rebuild Huffman tree -> Decode binary data -> Write original file -> End
```

## Class Diagram

```
HuffmanNode: data, freq, left, right
HuffmanTree: root, buildTree(), generateCodes(), getCodes()
Compressor: tree, compress(), buildFrequencyTable(), encodeData()
Decompressor: tree, decompress(), decodeData()
```

## Sample Files

- `sample.txt` (text)
- `sample.bin` (binary)

## Testing

- Compress and decompress sample files.
- Verify decompressed output matches original (use `diff` or `fc`).

## License

MIT
