#ifndef ENCODE_H
#define ENCODE_H

#include "main.h" // Contains user defined types like Status, OperationType, etc.

/*
 * Structure to store information required for
 * encoding secret file into the source Image.
 * It holds details about source image, secret file,
 * stego image, and intermediate data used during encoding.
 */

#define MAX_SECRET_BUF_SIZE 1             // Buffer size for reading secret file (in bytes)
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8) // Each byte of secret data needs 8 bytes of image data
#define MAX_FILE_SUFFIX 4                 // Maximum file extension length (e.g., ".txt")

typedef struct _EncodeInfo
{
    /* Source Image info */
    char *src_image_fname;                // Name of the source BMP file
    FILE *fptr_src_image;                 // File pointer for source BMP image
    char image_data[MAX_IMAGE_BUF_SIZE];  // Buffer to store image data for encoding operations

    /* Secret File Info */
    char *secret_fname;                   // Name of the secret file to hide
    FILE *fptr_secret;                    // File pointer for secret file
    char extn_secret_file[MAX_FILE_SUFFIX]; // Extension of secret file (e.g., ".txt")
    char secret_data[MAX_SECRET_BUF_SIZE];  // Buffer to store secret data being encoded
    int size_secret_file;                 // Total size of secret file in bytes
    int ext_size;                         // Length of secret file extension

    /* Stego Image Info */
    char *stego_image_fname;              // Output stego image filename
    FILE *fptr_stego_image;               // File pointer for stego (output) image

    /* Magic string */
    char magic[20];                       // Unique identifier string (used to verify hidden data)
    int magic_str_len;                    // Length of the magic string

} EncodeInfo;

/* Check operation type - determines if the user requested encode/decode */
OperationType check_operation_type(char *argv[]);

/* Read and validate encode args from command-line arguments */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);

/* Perform the encoding process (complete sequence) */
Status do_encoding(EncodeInfo *encInfo);

/* Get File pointers for input and output files */
Status open_files(EncodeInfo *encInfo);

/* Check if the source image has enough capacity to store secret data */
Status check_capacity(EncodeInfo *encInfo);

/* Get image size from BMP header (width * height * 3 bytes per pixel) */
uint get_image_size_for_bmp(FILE *fptr_image);

/* Get size of any file (used for secret and image files) */
uint get_file_size(FILE *fptr);

/* Copy BMP image header (first 54 bytes) from source to stego image */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

/* Encode the magic string (used as identifier during decoding) */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo);

/* Encode the magic string length (so decoder knows how many bytes to read) */
Status encode_magic_string_len(int len, EncodeInfo *encInfo);

/* Encode the secret file extension (e.g., ".txt", ".c") */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);

/* Encode the secret file extension length (number of characters in extension) */
Status encode_secret_file_extn_len(int len, EncodeInfo *encInfo);

/* Encode the total size of the secret file */
Status encode_secret_file_size(int file_size, EncodeInfo *encInfo);

/* Encode the entire secret file data byte-by-byte */
Status encode_secret_file_data(EncodeInfo *encInfo);

/* Encode a single byte of secret data into the LSB of 8 bytes of image data */
Status encode_byte_to_lsb(char data, char *image_buffer);

/* Encode a 32-bit integer (like size) into 32 bytes of image data using LSBs */
Status encode_size_to_lsb(int data, char *image_buffer);

/* Copy remaining image bytes after encoding (till EOF) from src to stego image */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif
