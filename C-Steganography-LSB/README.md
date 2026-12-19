# C-Steganography-LSB

## Project Overview
C-Steganography-LSB is a C programming project that implements image steganography using the Least Significant Bit (LSB) technique.

It hides secret text data inside a BMP image by modifying the least significant bits of image bytes. These modifications are very small and generally do not produce noticeable visual changes.

The hidden message can later be extracted from the stego image using the decoding process.

## Features
- Hide secret text inside a BMP image.
- Extract hidden text from a stego image.
- Uses the Least Significant Bit (LSB) technique.
- Checks image capacity before encoding.
- Uses a magic string to identify encoded images.
- Written in modular C programming.

## Technologies Used
- C Programming
- GCC Compiler
- File Handling
- Bitwise Operations
- LSB Steganography

## Project Structure
- `main.c` – Main program and operation selection.
- `encode.c` – Encoding implementation.
- `encode.h` – Encoding function declarations and structure.
- `decode.c` – Decoding implementation.
- `decode.h` – Decoding function declarations and structure.
- `common.h` – Common definitions.
- `types.h` – Status and operation types.

## Compilation

Compile the project using GCC:

```bash
gcc -Wall -Wextra -std=c11 main.c encode.c decode.c -o steganography
```

## Usage

### Encoding

```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

This hides the contents of `secret.txt` inside `beautiful.bmp` and generates `stego.bmp`.

### Decoding

```bash
./steganography -d stego.bmp decoded.txt
```

This extracts the hidden message and saves it in `decoded.txt`.

## Verification

Compare the original and decoded text files:

```bash
diff -s secret.txt decoded.txt
```

If both files are identical, the hidden message has been successfully recovered.

## Learning Outcomes
- Understanding image steganography.
- Practical implementation of bitwise operations.
- Understanding file handling in C.
- Working with binary image data.
- Developing modular C programs.

## Note
This project demonstrates basic LSB steganography. It hides the existence of a message but does not encrypt its contents.
