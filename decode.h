#ifndef DECODE_H
#define DECODE_H

#include "main.h" // Contains user defined types such as Status, OperationType, etc.

/*
 * Structure and function declarations for decoding a secret file
 * hidden within a stego image (BMP) using LSB (Least Significant Bit) technique.
 * 
 * This header provides:
 * - Structure definitions to store decode-related information.
 * - Function prototypes for performing all decoding operations.
 */

#define MAX_SECRET_BUF_SIZE 1                  // Buffer size for secret data (1 byte)
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)  // Image buffer size (8 times secret)
#define MAX_FILE_SUFFIX 4                      // Maximum file extension length (.txt, etc.)

/* Structure to hold all information required during decoding */
typedef struct _DecodeInfo
{
    /* Secret File Info */
    char *secret_fname;                        // Pointer to decoded secret filename
    FILE *fptr_secret;                         // File pointer for secret file 
    char extn_secret_file[MAX_FILE_SUFFIX];    // To store decoded secret file extension
    char secret_data[MAX_SECRET_BUF_SIZE];     // Buffer to store decoded secret data byte
    int size_secret_file;                      // Size of decoded secret file
    int de_ext_size;                           // Length of decoded secret file extension

    /* Stego Image Info */
    char *stego_image_fname;                   // Input stego BMP filename
    FILE *fptr_stego_image;                    // File pointer to stego image

    /* Magic string */
    char decoded_magic[20];                    // Buffer to store decoded magic string
    char Magic_string[20];                     // User-provided magic string for validation
    int magic_str_len;                         // Length of decoded magic string

    /* Output file */
    char output_fname[50];                     // Output filename (decoded secret output)
    FILE *fptr_output_file;                    // File pointer for output file

} DecodeInfo;

/* Check operation type decode based on command line arguments */
OperationType check_operation_type(char *argv[]);

/* Read and validate decode arguments from command line */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding process */
Status do_decoding(DecodeInfo *decInfo);

/* Open required files  */
Status decode_open_files(DecodeInfo *decInfo);

/* Get file size of given file pointer */
uint get_file_size(FILE *fptr);

/* Copy BMP image header from source to destination file */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

/* Decode and store magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode and store the magic string length */
Status decode_magic_string_len(int *len, DecodeInfo *decInfo);

/* Decode secret file extension length */
Status decode_secret_file_extn_len(int *len, DecodeInfo *decInfo);

/* Decode secret file extension and create output file */
Status decode_secret_file_extn(const char *file_extn, DecodeInfo *decInfo);

/* Decode secret file size from image data */
Status decode_secret_file_size(int file_size, DecodeInfo *decInfo);

/* Decode secret file data and write to output */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a single byte from 8 LSBs of image data */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode an integer from 32 LSBs of image data */
Status decode_size_from_lsb(int *data, char *image_buffer);

/* Validate decoded magic string with user-provided magic string */
Status validate_magic_string(DecodeInfo *decInfo);

#endif
