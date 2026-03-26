# LSB Image Steganography — C Project

A command-line application written in C that hides and extracts secret data inside 24-bit BMP images using the **Least Significant Bit (LSB)** technique — without affecting the visual quality of the image.

## How It Works

- Each bit of the secret file is embedded into the LSB of image pixel bytes
- A magic string `#*` is used to verify and authenticate stego images during decoding
- The stego image is visually identical to the original — pixel-level changes only

## Features

- Encode any file (`.txt`, `.c`, `.sh`, `.h`) into a BMP image
- Decode and extract hidden files from stego images
- Checks image capacity before encoding
- Magic string validation for secure decoding
- Supports multiple secret file formats
- Retains original image dimensions and quality

## Project Structure

```
LSB-Steganography/
├── main.c          # Entry point — handles encode/decode routing
├── main.h          # Enums: OperationType, Status, uint
├── encode.c        # Full encoding logic
├── encode.h        # EncodeInfo struct and encoding function declarations
├── decode.c        # Full decoding logic
├── decode.h        # DecodeInfo struct and decoding function declarations
├── common.h        # Shared constants (magic string)
├── types.h         # User-defined types (Status, uint)
├── beautiful.bmp   # Sample source BMP image for testing
├── secret.txt      # Sample secret file for encoding test
└── output.txt      # Output file after decoding
```

## Getting Started

### Prerequisites

- GCC compiler
- Linux / Unix environment

### Build

```bash
# Clone the repository
git clone https://github.com/<your-username>/LSB-Steganography.git
cd LSB-Steganography

# Compile
gcc main.c encode.c decode.c -o stego
```

## Usage

### Encoding (hide a secret file inside a BMP image)

```bash
./stego -e <source.bmp> <secret_file> <output_stego.bmp>
```

**Example:**
```bash
./stego -e beautiful.bmp secret.txt stego.bmp
```

**Output:**
```
[INFO] Mode: ENCODING
[INFO] All input files validated. Starting encoding process...
[SUCCESS] Secret file has been encoded into the BMP image successfully!
          Output (stego image): stego.bmp
```

### Decoding (extract hidden file from stego image)

```bash
./stego -d <stego.bmp> <output_filename>
```

**Example:**
```bash
./stego -d stego.bmp output.txt
```

**Output:**
```
[INFO] Mode: DECODING
[INFO] Input stego image validated. Starting decoding process...
[SUCCESS] Secret file extraction complete!
          Output file prefix : output.txt
```

## Error Handling

| Error | Message |
|-------|---------|
| Insufficient image capacity | `Error: Image does not have sufficient capacity` |
| Invalid BMP file | `Error: Invalid argument for encoding/decoding` |
| File not found | `ERROR: Unable to open file` |
| Wrong magic string | `Error: Magic string mismatch` |

## Technologies Used

- **Language:** C
- **Concepts:** Bitwise Operations, File Handling, BMP Image Format, LSB Technique, Command-Line Arguments, Structs

## Author

**Amar C M**  
Embedded Systems Engineer  
[LinkedIn](https://linkedin.com/in/amar-c-m-233375224) | amarcm1502@gmail.com
