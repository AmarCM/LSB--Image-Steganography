#ifndef TYPES_H              // Header guard to prevent multiple inclusion of this file
#define TYPES_H

typedef enum                 // Define an enumeration type for representing function status
{
    e_failure,               // Indicates that an operation or function has failed
    e_success                // Indicates that an operation or function has succeeded
} Status;                    // The enum is named 'Status' and used as a return type for functions

#endif                        // End of header guard
