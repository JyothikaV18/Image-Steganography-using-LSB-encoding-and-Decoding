#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *argv[])
{
    if(argv[1] != NULL && strcmp(argv[1], "-e") == 0)
        return e_encode;

    else if(argv[1] != NULL && strcmp(argv[1], "-d") == 0)
        return e_decode;

    else
        return e_unsupported;
}

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Usage:\n");
        printf("./a.out -e <src.bmp> <secret.txt> <stego.bmp optional>\n");
        printf("./a.out -d <stego.bmp> <output optional>\n");
        return 0;
    }

    OperationType option = check_operation_type(argv);

    if(option == e_encode)
    {
        EncodeInfo encInfo;

        printf("   Selected Encoding   \n");

        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("Read and validate encode arguments successfully\n");

            if(do_encoding(&encInfo) == e_success)
            {
                printf("< Encoding Completed Successfully >\n");
            }
            else
            {
                printf("Encoding Failed\n");
            }
        }
        else
        {
            printf("Invalid encoding arguments\n");
        }
    }
    else if(option == e_decode)
    {
        DecodeInfo decInfo;

        printf("   Selected Decoding   \n");

        if(read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("Read and validate decode arguments successfully\n");

            if(do_decoding(&decInfo) == e_success)
            {
                printf("< Decoding Completed Successfully >\n");
            }
            else
            {
                printf("Decoding Failed\n");
            }
        }
        else
        {
            printf("Invalid decoding arguments\n");
        }
    }
    else
    {
        printf("Unsupported Option\n");
    }

    return 0;
}
