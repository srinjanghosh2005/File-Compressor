# File Compressor (zipzip)

A simple command-line file compression and decompression tool written in C.

## Overview

This project implements a basic file compression utility (`zzip`) that can:
- **Compress** a file into a `.zz` archive using block-frequency encoding
- **Decompress** a `.zz` archive back to the original file

The compression algorithm works by:
1. Reading the input file and building a frequency table of 4-byte integer blocks
2. Sorting blocks by frequency (most frequent first)
3. Filtering the most frequent blocks into a "blocklist" and remaining unique blocks into a "uniqlist"
4. Encoding the output using references to the blocklist/uniqlist

## Files

| File | Description |
|------|-------------|
| `zipzip.c` | Main source code containing compression (`zzip`), decompression (`zunzip`), and supporting algorithms |
| `zipzip.h` | Header file with type definitions, macros, and function declarations |
| `Makefile` | Build configuration using gcc |

## Building

```bash
make
# or
make zz
```

This produces the `zz` executable.

### Build Details

- Compiler: `gcc` (path: `C:/msys64/ucrt64/bin/gcc.exe`)
- Flags: `-Wall -I. -std=c23`
- Output: `zz` from `zipzip.o`

## Usage

### Compression (create `.zz` archive)

```bash
zz <filename>
```

Or explicitly:
```bash
zz [-d] <file>
```

- If no `-d` flag: compresses `<file>` to `<file>.zz`
- The `-d` flag is recognized but currently used for decompression mode detection

### Decompression (restore original file)

```bash
zz -d <file>
```

Or with two arguments:
```bash
zz <inputfile> <outputfile>
```

- `zz -d archive.zz` → extracts to `archive_out` (or `archive_out` depending on version)
- `zz archive.zz output.txt` → extracts to `output.txt`

### Examples

```bash
# Compress a file
zz mydata.txt

# Decompress a .zz file
zz -d mydata.txt.zz

# Decompress to custom output name
zz mydata.txt.zz restored.txt
```

## How It Works

### Compression (`zzip`)

1. **Read input file** - loads the entire file into memory
2. **Build frequency table** - counts occurrences of each 4-byte integer block
3. **Sort by frequency** - arranges blocks from most to least frequent
4. **Filter blocks** - separates top 4095 most frequent blocks (blocklist) from the rest (uniqlist)
5. **Generate header** - creates a header containing magic bytes, version, file size, and block/uniq list sizes
6. **Encode data** - replaces repeated blocks with short references (2 bytes) pointing into the blocklist/uniqlist
7. **Write output** - saves the compressed data to `.zz` file

### Decompression (`zunzip`)

1. **Read input `.zz` file** - parses the header and block/uniq lists
2. **Validate header** - checks structural integrity
3. **Decode data** - reverses the encoding by looking up block/uniq references
4. **Write output** - restores the original file

### Data Structures

- **`header`** - Contains: magic (`ZZ\0`), version, file size, blocklist count, uniqlist count
- **`amtentry`** - Frequency entry: block integer, count (amt)
- **`amtlist`** - Linked list of `amtentry` sorted by frequency
- **`blocklist`** - Array of `int32` containing the most frequent blocks
- **`uniqlist`** - Array of `int32` containing remaining unique blocks

### Encoding Format

Each 4-byte block in the output is encoded as a 2-byte value:
- Bits 12-15: repeat count (1-15) shifted left 12 positions
- Bits 0-11: block index into blocklist or uniqlist
- `repeat=0`: literal uniq reference
- `repeat=1`: single block reference from blocklist
- `repeat>1`: repeated block copies from blocklist

## Algorithm Details

The compressor uses a frequency-based approach similar to Huffman coding but simpler:
- Frequent 4-byte sequences get short 2-byte references
- Infrequent sequences are stored literally in the uniq list
- The split point (4095 blocks max in blocklist) balances header size vs. encoding savings

The uncompressor handles three encoding modes:
1. **No repeat** (`repeat=0`): copy from uniqlist
2. **Single repeat** (`repeat=1`): copy from blocklist
3. **Multiple repeats** (`repeat>1`): copy N copies from blocklist

## Limitations

- **Max file size**: 33,556 bytes (`Maxfilesz`)
- **Max blocks**: 4,095 in blocklist, 4,095 in uniqlist
- **Block size**: 4 bytes (32-bit integers)
- **Repeat limit**: 15 repetitions per block
- **Not optimal for**: Small files, already-compressed data, or files with random content