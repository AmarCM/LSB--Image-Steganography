#include <stdio.h>
#include <string.h>
#include "decode.h"

/* Function to decode a single byte from 8 LSBs of image data */
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    int i, n = 7;
    char result = 0;

    for(i = 0; i <= 7; i++)                     // Loop through 8 bytes
    {
        int bit = image_buffer[i] & 1;          // Extract LSB from each byte
        bit = (bit << n);                       // Shift to corresponding bit position
        result = result | bit;                  // Combine bits into final byte
        n--;                                    // Decrease bit position
    }
    *data = result;                             // Store the decoded byte
    return e_success;
}

/* Function to decode an integer (32 bits) from 32 LSBs of image data */
Status decode_size_from_lsb(int *data, char *image_buffer)
{
    int i, n = 32;
    int result = 0;

    for(i = 0; i < 32; i++)                     // Loop through 32 bytes
    {
        int bit = image_buffer[i] & 1;          // Extract LSB
        bit = (bit << n);                       // Shift to corresponding bit position
        result = result | bit;                  // Combine into integer
        n--;
    }
    *data = result;                             // Store decoded integer
    return e_success;
}

/* Function to open the stego image file for decoding */
Status decode_open_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if(decInfo->fptr_stego_image == NULL)       // Check if file opened successfully
    {
        perror("fopen");
        fprintf(stderr, "ERROR : Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    printf("Position of offset in stego file  : %ld\n", ftell(decInfo->fptr_stego_image));
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);  // Skip BMP header (54 bytes)
    printf("Position of offset in stego file  : %ld\n", ftell(decInfo->fptr_stego_image));
    return e_success;
}

/* Function to decode the length of the magic string */
Status decode_magic_string_len(int *len, DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);  // Read 32 bytes from image
    decode_size_from_lsb(len, buffer);                 // Decode 32 bits into integer
    decInfo->magic_str_len = *len;                     // Store decoded length
    printf("Magic string length : %d\n", decInfo->magic_str_len);
    return e_success;
}

/* Function to decode and store the magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    for(int i = 0; i < (decInfo->magic_str_len); i++)  // Loop through each character
    {
        char buffer[8];
        fread(buffer, 1, 8, decInfo->fptr_stego_image); // Read 8 bytes for each char
        decode_byte_from_lsb(&decInfo->decoded_magic[i], buffer); // Decode byte
    }
    decInfo->decoded_magic[decInfo->magic_str_len] = '\0'; // Null terminate decoded string
    //printf("Magic_string is : %s\n", decInfo->decoded_magic);
    return e_success;
}

/* Function to validate decoded magic string with user input */
Status validate_magic_string(DecodeInfo *decInfo)
{
    
}

/* Function to decode the length of secret file extension */
Status decode_secret_file_extn_len(int *len, DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);   // Read 32 bytes
    decode_size_from_lsb(len, buffer);                  // Decode extension length
    decInfo->de_ext_size = *len;                        // Store decoded size
    printf("Extension length : %d\n", decInfo->de_ext_size);
    return e_success;
}

/* Function to decode secret file extension and create output file */
Status decode_secret_file_extn(const char *file_extn, DecodeInfo *decInfo)
{
    char output[50];
    for(int i = 0; i < (decInfo->de_ext_size); i++)     // Loop through extension characters
    {
        char buffer[8];
        fread(buffer, 1, 8, decInfo->fptr_stego_image); // Read 8 bytes per char
        decode_byte_from_lsb(&output[i], buffer);        // Decode one character
    }
    output[decInfo->de_ext_size] = '\0';                // Null terminate decoded extension
    decInfo->secret_fname = output;                     // Store decoded extension
    printf("Secret file Extenxion is : %s\n", decInfo->secret_fname);
    strcat(decInfo->output_fname, decInfo->secret_fname); // Combine output filename and ext
    decInfo->fptr_output_file = fopen(decInfo->output_fname, "w"); // Create output file
    if(decInfo->fptr_output_file == NULL)               // Check for success
    {
        perror("fopen");
        fprintf(stderr, "ERROR : Unable to open file %s\n", decInfo->output_fname);
        return e_failure;
    }
    printf("Output file created : %s\n", decInfo->output_fname);
    return e_success;
}

/* Function to decode size of secret file */
Status decode_secret_file_size(int file_size, DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);   // Read 32 bytes
    decode_size_from_lsb(&file_size, buffer);           // Decode into integer
    decInfo->size_secret_file = file_size;              // Store size
    printf("Secret file size is : %d\n", decInfo->size_secret_file);
    return e_success;
}

/* Function to decode secret file data and write to output file */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;
    for(int i = 0; i < decInfo->size_secret_file; i++)  // Loop through each byte of secret
    {
        fread(buffer, 1, 8, decInfo->fptr_stego_image); // Read 8 bytes
        decode_byte_from_lsb(&ch, buffer);              // Decode one byte
        fputc(ch, decInfo->fptr_output_file);           // Write to output file
    }
   return e_success;
}

/* Main decoding function - orchestrates all decoding steps */
Status do_decoding(DecodeInfo *decInfo)
{
    if (decode_open_files(decInfo) == e_failure)        // Step 1: Open files
    {
        printf("File opening failed!\n");
        return e_failure;
    }
    if (decode_magic_string_len(&decInfo->magic_str_len, decInfo) == e_failure) // Step 2: Decode magic string length
    {
        printf("Magic string length is not decoded\n");
        return e_failure;
    }
    if (decode_magic_string(decInfo->decoded_magic, decInfo) == e_failure)      // Step 3: Decode magic string
    {
        printf("Magic string is not decoded\n");
        return e_failure;
    }
    if(validate_magic_string(decInfo) == e_failure)      // Step 4: Validate magic string
    {
        printf("Authentication failed.Please Try again?\n");
        return e_failure;
    }
    if (decode_secret_file_extn_len(&decInfo->de_ext_size, decInfo) == e_failure) // Step 5: Decode extension length
    {
        printf("Extension length is not decoded\n");
        return e_failure;
    }
    if (decode_secret_file_extn(decInfo->secret_fname, decInfo) == e_failure)     // Step 6: Decode extension
    {
        printf("Extension is not decoded\n");
        return e_failure;
    }
    if (decode_secret_file_size(decInfo->size_secret_file, decInfo) == e_failure) // Step 7: Decode secret file size
    {
        printf("Secret file size is not decoded\n");
        return e_failure;
    }
    if (decode_secret_file_data(decInfo) == e_failure)   // Step 8: Decode secret data
    {
        printf("Secret file data is not decoded\n");
        return e_failure;
    }
    printf("Secret file data is decoded successfully\n");

    fclose(decInfo->fptr_stego_image);                   // Close image file
    fclose(decInfo->fptr_output_file);                   // Close output file

    return e_success;
}

/* Function to read and validate decoding arguments from command line */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    char str[20];
    char def_fname[20] = "Output";
    if(strstr(argv[2], ".bmp") != NULL)                  // Check if input file is BMP
    {
        printf(".bmp file is present\n");
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf(".bmp file is not present\n");
        return e_failure;
    }
    if(argv[3] == NULL)                                  // If output file name not given
    {
        argv[3] = def_fname;
    }
    strcpy(str, argv[3]);
    for(int i= 0 ; str[i] != '\0'; i++)                  // Remove any extension from name
    {
        if(str[i] == '.')
        {
            str[i] = '\0';
        }
    }
    strcpy(decInfo->output_fname, str);                  // Store base output file name
    printf("File name is : %s\n", decInfo->output_fname);
    return e_success;
}
