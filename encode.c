#include <stdio.h>
#include <string.h>
#include "encode.h"

/* Function to get file size in bytes */
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);                 // Move file pointer to end of file
    return ftell(fptr);                       // Return current position 
}

/* Function to encode one byte of data into 8 bytes of image data using LSB method */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
   int i, n = 7;                                // Start from MSB (bit 7)
   for(i = 0; i <= 7; i++)
   {
        int mask = 1 << n;                    
        int get = data & mask;                    // Extract bit from data
        image_buffer[i] = image_buffer[i] & ~1;   // Clear LSB of image byte
        get = (get >> n);                         // Shift extracted bit to LSB position
        image_buffer[i] = image_buffer[i] | get;  // Insert the data bit into LSB
        n--;                                      // Move to next lower bit
   }
   return e_success;
}

/* Function to encode an integer (size) into 32 bytes of image data using LSB */
Status encode_size_to_lsb(int data, char *image_buffer)
{
   int i, n = 32;                             // Total 32 bits in integer
   for(i = 0; i < 32; i++)
   {
        int mask = 1 << n;                    // Create mask for bit 'n'
        int get = data & mask;                // Extract that bit
        image_buffer[i] = image_buffer[i] & ~1;   // Clear LSB
        get = (get >> n);                     // Shift bit to LSB
        image_buffer[i] = image_buffer[i] | get;  // Write bit to LSB
        n--;                                  // Decrement bit position
   }
   return e_success;
}

/* Function to check whether the source image has enough capacity to store secret data */
Status check_capacity(EncodeInfo *encInfo)
{
   // Calculate and print details about magic string, file size, and extension
    encInfo->magic_str_len = strlen(encInfo->magic);
    printf("Length : %d\n", encInfo->magic_str_len);
    int sizeof_magic_len = sizeof(encInfo->magic_str_len);
    printf("sizeof Magic string : %d\n", sizeof_magic_len );
    
    // Extract secret file extension
    char *secret_ext = strstr(encInfo->secret_fname, ".");
    for(int i = 0; i < MAX_FILE_SUFFIX; i++)
    {
        encInfo->extn_secret_file[i] = secret_ext[i];
    }
    printf("Extension of Secret file: %s\n", encInfo->extn_secret_file);
    encInfo->ext_size = strlen(secret_ext);
    printf("Length of secret extension : %d\n", encInfo->ext_size);
    
    // Calculate size of secret file
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    printf("Size of Secret data : %d\n", encInfo->size_secret_file);
    printf("Size of Secret file : %ld\n", sizeof(encInfo->size_secret_file));

    // Get source image size in bytes
    int file_size = get_image_size_for_bmp(encInfo->fptr_src_image);
    printf("Size Of Source image : %d\n", file_size);

    // Calculate total bytes needed for encoding
    int bytes_encode;
    bytes_encode= sizeof_magic_len + encInfo->magic_str_len + encInfo->ext_size +
        encInfo->size_secret_file  + sizeof(encInfo->size_secret_file) + sizeof(encInfo->ext_size);
    printf("Capacity checking : %d\n", bytes_encode * 8);

    // Verify if image can hold secret data
    if((bytes_encode*8) <= file_size - 54)   // Exclude header (54 bytes)
    {
        fseek(encInfo->fptr_src_image, 0, SEEK_SET);  // Reset pointer
        return e_success;
    }
    else
    {
        return e_failure;
    } 
}

/* Function to get image size (width * height * 3 bytes per pixel) */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    fseek(fptr_image, 18, SEEK_SET);          // Move to width field in BMP header
    fread(&width, sizeof(int), 1, fptr_image);
    printf("Width = %u\n", width);
    fread(&height, sizeof(int), 1, fptr_image);
    printf("Height = %u\n", height);
    return width * height * 3;                // Each pixel has 3 bytes (RGB)
}

/* Function to open all required files (source, secret, stego) */
Status open_files(EncodeInfo *encInfo)
{
    // Open source image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR : Unable to open the file %s\n", encInfo->src_image_fname);
        return e_failure;
    }

    // Open secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR : Unable to open the file %s\n", encInfo->secret_fname);
        return e_failure;
    }

    // Open output stego image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR : Unable to open the file %s\n", encInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

/* Function to encode length of magic string into LSBs of image */
Status encode_magic_string_len(int len, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, encInfo->fptr_src_image);     // Read 32 bytes from image
    encode_size_to_lsb(len, buffer);                   // Encode size into 32 bytes
    fwrite(buffer, 1, 32, encInfo->fptr_stego_image);  // Write modified bytes
    return e_success;
}

/* Function to encode actual magic string into image */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    for(int i = 0; i < encInfo->magic_str_len; i++)
    {
        char buffer[8];
        fread(buffer, 1, 8, encInfo->fptr_src_image);  // Read 8 bytes for one character
        encode_byte_to_lsb(magic_string[i], buffer);   // Encode character into 8 LSBs
        fwrite(buffer, 1, 8, encInfo->fptr_stego_image);
    }
    return e_success;
}

/* Function to encode secret file extension length */
Status encode_secret_file_extn_len(int len, EncodeInfo *encInfo)
{
    char buffer[32];  
    fread(buffer, 1, 32, encInfo->fptr_src_image);     // Read 32 bytes
    encode_size_to_lsb(len, buffer);                   // Encode extension length
    fwrite(buffer, 1, 32, encInfo->fptr_stego_image);
    return e_success;
}

/* Function to encode secret file extension (like .txt, .c, etc.) */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    for(int i = 0; i < encInfo->ext_size; i++)
    {
        char buffer[8];
        fread(buffer, 1, 8, encInfo->fptr_src_image);  // Read 8 bytes per char
        encode_byte_to_lsb(file_extn[i], buffer);      // Encode one char
        fwrite(buffer, 1, 8, encInfo->fptr_stego_image);
    }
    return e_success;
}

/* Function to encode secret file size */
Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, encInfo->fptr_src_image);     // Read 32 bytes
    encode_size_to_lsb(file_size, buffer);             // Encode size
    fwrite(buffer, 1, 32, encInfo->fptr_stego_image);
    return e_success;
} 

/* Function to encode secret file data byte-by-byte into the image */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    while(fread(&ch, 1, 1, encInfo->fptr_secret) == 1) // Read 1 byte from secret file
    {
        char buffer[8];
        if(fread(buffer, 1, 8, encInfo->fptr_src_image) < 8) // Read 8 bytes from image
        {
            return e_failure;
        }
        encode_byte_to_lsb(ch, buffer);               // Encode byte
        fwrite(buffer, 1, 8, encInfo->fptr_stego_image);
    }
    return e_success;
}

/* Function to copy remaining image data after encoding secret data */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;
    while ((ch = fgetc(fptr_src)) != EOF)             // Copy till EOF
    {
        fputc(ch, fptr_dest);
    }
    return e_success;
}

/* Function to validate and read command line arguments for encoding */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // Validate source BMP image
    if(strstr(argv[2], ".bmp") != NULL)
    {
        printf(".bmp file is present\n");
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf(".bmp is not present\n");
        return e_failure;
    }
   
    // Validate secret file type (.txt, .c, .bmp, .csv)
    if(strstr(argv[3], ".txt") != NULL || strstr(argv[3], ".c") != NULL ||
       strstr(argv[3], ".bmp") != NULL || strstr(argv[3], ".csv") != NULL)
    {
        encInfo->secret_fname = argv[3];
        printf("%s file is present\n", argv[3]);
        
    }
    else
    {
        printf("%s file is not present\n", argv[3]);
        return e_failure;
    }

    // Handle optional output filename
    if(argv[4]==NULL){
           encInfo->stego_image_fname="stego.bmp";
           printf("Using default file name stego.bmp\n");
    }
    else if (strstr(argv[4], ".bmp") != NULL)
    {
        printf("%s is present\n", argv[4]);
        encInfo->stego_image_fname = argv[4];
    }
    return e_success;
}

/* Function to copy BMP file header (54 bytes) to stego image */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    fread(buffer, 1, 54, fptr_src_image);             // Read header
    fwrite(buffer, 1, 54, fptr_dest_image);           // Write header
    int res = ftell(fptr_dest_image);                 // Verify position after header
    if(res == 54)
        return e_success;
    else
        return e_failure;
}

/* Main function to perform complete encoding process */
Status do_encoding(EncodeInfo *encInfo)
{
    // Step 1: Open required files
    if (open_files(encInfo) == e_failure)
    {
        printf("File opening failed!\n");
        return e_failure;
    }

    // Step 2: Check capacity of source image
    if (check_capacity(encInfo) == e_failure)
    {
        printf("Check capacity is failed!\n");
        return e_failure;
    }
    printf("Check capacity is success!\n");

    // Step 3: Copy BMP header
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("BMP header not copied successfully\n");
        return e_failure;
    }
    printf("BMP header is copied successfully\n");

    // Step 4: Encode magic string length
    if (encode_magic_string_len(encInfo->magic_str_len, encInfo) == e_failure)
    {
        printf("Magic string length is not encoded\n");
        return e_failure;
    }
    printf("Magic string length is copied successfully\n");

    // Step 5: Encode magic string
    if (encode_magic_string(encInfo->magic, encInfo) == e_failure)
    {
        printf("Magic string is not encoded\n");
        return e_failure;
    }
    printf("Magic string data is copied successfully\n");

    // Step 6: Encode secret file extension length
    if (encode_secret_file_extn_len(encInfo->ext_size, encInfo) == e_failure)
    {
        printf("Secret file Extension length is not encoded\n");
        return e_failure;
    }
    printf("Secret file extension length is copied successfully\n");

    // Step 7: Encode secret file extension
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("Secret file Extension is not encoded\n");
        return e_failure;
    }
    printf("Secret file extension is copied successfully\n");

    // Step 8: Encode secret file size
    fseek(encInfo->fptr_secret, 0, SEEK_SET);
    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Secret file size is not encoded\n");
        return e_failure;
    }
    printf("Secret file size is copied successfully\n");

    // Step 9: Encode secret file data
    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Secret file data is not encoded\n");
        return e_failure;
    }
    printf("Secret file data is copied successfully\n");

    // Step 10: Copy remaining image data
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Remaining image data is not encoded\n");
        return e_failure;
    }
    printf("Remaining image data is copied successfully\n");

    return e_success;
}
