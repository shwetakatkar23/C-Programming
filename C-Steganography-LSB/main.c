
#include <stdio.h>
#include <string.h>

#include "types.h"
#include "encode.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    EncodeInfo encInfo = {0};
    DecodeInfo decInfo = {0};

    if (argc < 2)
    {
        printf("Usage:\n");
        printf("Encoding: ./steganography -e source.bmp secret.txt output.bmp\n");
        printf("Decoding: ./steganography -d stego.bmp output.txt\n");
        return 1;
    }

    if (strcmp(argv[1], "-e") == 0)
    {
        if (argc != 5)
        {
            printf("Invalid encoding arguments.\n");
            return 1;
        }

        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            if (do_encoding(&encInfo) == e_success)
                printf("Encoding successful!\n");
            else
                printf("Encoding failed!\n");
        }
        else
        {
            printf("Invalid encoding input files.\n");
        }
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        if (argc != 4)
        {
            printf("Invalid decoding arguments.\n");
            return 1;
        }

        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            if (do_decoding(&decInfo) == e_success)
                printf("Decoding successful!\n");
            else
                printf("Decoding failed!\n");
        }
        else
        {
            printf("Invalid decoding input files.\n");
        }
    }
    else
    {
        printf("Unsupported operation.\n");
        return 1;
    }

    return 0;
}
