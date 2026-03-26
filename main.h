#ifndef TYPES_H         // Header guard to prevent multiple inclusion of this header file
#define TYPES_H

/* User defined types */
typedef unsigned int uint;    // Define 'uint' as an alias for 'unsigned int' for convenience

/* Status will be used in fn. return type */
typedef enum
{
    e_success,   // Indicates successful execution of a function
    e_failure    // Indicates failure in function execution
} Status;       // Enum type 'Status' to represent success or failure status

/* Enum to represent type of operation (encode/decode) */
typedef enum
{
    e_encode,        // Operation type for encoding (hiding data)
    e_decode,        // Operation type for decoding (extracting data)
    e_unsupported    // Operation type for unsupported or invalid input
} OperationType;     // Enum type 'OperationType' to identify user's chosen operation

#endif               // End of header guard
