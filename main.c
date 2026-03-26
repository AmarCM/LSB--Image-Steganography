#include <stdio.h>          // Standard I/O library for file operations and printing
#include <string.h>         // For string manipulation functions like strcmp()
#include "encode.h"         // Header file for encoding functions and structures
#include "decode.h"         // Header file for decoding functions and structures
#include "main.h"           // Header file containing main program enums and type definitions

int main(int argc, char *argv[])
{
    // Check if user has provided sufficient command-line arguments
    if (argc < 2) 
    {
        printf("[ERROR] Not enough arguments provided!\n");
        printf("Please run the program with either encoding (-e) or decoding (-d) options.\n");
        return e_failure;  // Return failure if insufficient arguments
    }

    // Determine whether the operation is encoding or decoding
    OperationType op = check_operation_type(argv);

    // If operation is encoding
    if (op == e_encode)
    {
        printf("[INFO] Mode: ENCODING\n");
        EncodeInfo encInfo; // Structure to hold encoding-related information

        // Validate input arguments and initialize EncodeInfo structure
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("[INFO] All input files validated. Starting encoding process...\n");

            // Perform encoding operation
            int res = do_encoding(&encInfo);

            // Check if encoding was successful
            if (res == e_success)
            {
                printf("[SUCCESS] Secret file has been encoded into the BMP image successfully!\n");
                printf("          Output (stego image): %s\n", encInfo.stego_image_fname);
            }
            else
            {
                printf("[FAILURE] Encoding process failed. Please check logs above for details.\n");
            }
        }
        else
        {
            // If validation fails, display an error message
            printf("[ERROR] Input file validation failed. Please check your argument order and file types.\n");
            return e_failure;
        }

        // Return success after completing encoding
        return e_success;
    }
    // If operation is decoding
    else if (op == e_decode)
    {
        printf("[INFO] Mode: DECODING\n");
        DecodeInfo decInfo; // Structure to hold decoding-related information

        // Validate decoding input arguments and initialize DecodeInfo structure
        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("[INFO] Input stego image validated. Starting decoding process...\n");

            // Perform decoding operation
            int res = do_decoding(&decInfo);

            // Check if decoding was successful
            if (res == e_success)
            {
                printf("[SUCCESS] Secret file extraction complete!\n");
                printf("          Output file prefix : %s\n", decInfo.output_fname);
                printf("          Decoded file created and written from hidden BMP data.\n");
            }
            else
            {
                printf("[FAILURE] Decoding process failed. Could not extract the secret file.\n");
            }
        }
        else
        {
            // If validation fails, display an error message
            printf("[ERROR] Input file validation failed. Please ensure you pass a valid stego BMP file and output name.\n");
            return e_failure;
        }

        // Return success after completing decoding
        return e_success;
    }
    else
    {
        // If user entered an invalid operation option
        printf("[ERROR] Unsupported operation. Use -e for encoding or -d for decoding.\n");
        return e_failure;
    }
}


// Function to determine the type of operation (encode/decode)
OperationType check_operation_type(char *argv[])
{
    // If user passed "-e", it's encoding mode
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    // If user passed "-d", it's decoding mode
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    // Otherwise, unsupported operation
    else
    {
        return e_unsupported;
    }
}
