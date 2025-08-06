#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include<string.h>


/* Check operation type */
OperationType check_operation_type(char *argv[])
{
    if(!strcmp(argv[1],"-e"))
        //printf("Selected Encoding\n");
        return e_encode;    //return 0
    else if(!strcmp(argv[1],"-d"))
        //printf("Selected Decoding\n");
        return e_decode;    //return 1
    else
        //printf("Invalid input");
        return e_unsupported;   //return 2;

}


int main(int arc,char *argv[])
{
    switch (check_operation_type(argv))
    {
    case e_encode:
    {
        EncodeInfo encode;
        printf("Selected Encoding\n");
        
        if (read_and_validate_encode_args(argv, &encode) == e_success)
        {
            // perform encoding
            if (do_encoding(&encode) == e_success)
                printf("Encoding completed successfully\n");
            else
                printf("Encoding failed\n");
        }
        else
        {
            printf("Read and validate not completed successfully\n");
            return 1;
        }
        break;
    }
 case e_decode:
    {
        DecodeInfo decode;
        printf("Selected Decoding\n");
        if (read_and_validate_decode_args(argv, &decode) == e_success)
        {
            // perform decoding
            if (do_decoding(&decode) == e_success)
                printf("Decoding completed successfully\n");
            else
                printf("Decoding failed\n");
        }
        else
        {
            printf("Read and validate not completed successfully\n");
            return 1;
        }
        break;
    }
    
    default:
        printf("Invalid input\n");
        break;
    }
}
