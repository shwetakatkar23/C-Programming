#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr(argv[2], ".bmp") == NULL)
        return e_failure;

    if (strstr(argv[3], ".txt") == NULL)
        return e_failure;

    decInfo->stego_image_fname = argv[2];
    decInfo->output_fname = argv[3];

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        return e_failure;
    }

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if (decInfo->fptr_output == NULL)
    {
        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;

        return e_failure;
    }

    return e_success;
}

Status decode_byte_from_lsb(unsigned char *data, FILE *fptr_stego_image)
{
    unsigned char image_buffer[8];
    unsigned char decoded_byte = 0;

    if (fread(image_buffer, 1, 8, fptr_stego_image) != 8)
    {
        return e_failure;
    }

    for (int i = 0; i < 8; i++)
    {
        decoded_byte = (decoded_byte << 1) | (image_buffer[i] & 1);
    }

    *data = decoded_byte;

    return e_success;
}

Status decode_magic_string(FILE *fptr_stego_image)
{
    char decoded_magic_string[sizeof(MAGIC_STRING)] = {0};

    for (int i = 0; i < (int)strlen(MAGIC_STRING); i++)
    {
        if (decode_byte_from_lsb((unsigned char *)&decoded_magic_string[i],
                                 fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
    }

    if (strcmp(decoded_magic_string, MAGIC_STRING) == 0)
    {
        return e_success;
    }

    return e_failure;
}

Status decode_size_from_lsb(uint *size, FILE *fptr_stego_image)
{
    unsigned char image_buffer[32];
    uint decoded_size = 0;

    if (fread(image_buffer, 1, 32, fptr_stego_image) != 32)
    {
        return e_failure;
    }

    for (int i = 0; i < 32; i++)
    {
        decoded_size = (decoded_size << 1) | (image_buffer[i] & 1);
    }

    *size = decoded_size;

    return e_success;
}
Status decode_secret_file_data(uint size, FILE *fptr_stego_image, FILE *fptr_output)
{
    unsigned char decoded_byte;

    for (uint i = 0; i < size; i++)
    {
        if (decode_byte_from_lsb(&decoded_byte, fptr_stego_image) == e_failure)
        {
            return e_failure;
        }

        if (fwrite(&decoded_byte, 1, 1, fptr_output) != 1)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    uint secret_size;
    Status status = e_failure;

    // Step 1: Open files
    if (open_decode_files(decInfo) == e_failure)
    {
        printf("Error opening decoding files.\n");
        goto cleanup;
    }

    // Step 2: Skip the 54-byte BMP header
    if (fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
    {
        goto cleanup;
    }

    // Step 3: Decode and verify magic string
    if (decode_magic_string(decInfo->fptr_stego_image) == e_failure)
    {
        printf("Invalid magic string.\n");
        goto cleanup;
    }

    // Step 4: Decode secret file size
    if (decode_size_from_lsb(&secret_size,
                             decInfo->fptr_stego_image) == e_failure)
    {
        goto cleanup;
    }

    // Step 5: Decode secret file contents
    if (decode_secret_file_data(secret_size,
                                decInfo->fptr_stego_image,
                                decInfo->fptr_output) == e_failure)
    {
        goto cleanup;
    }

    status = e_success;

cleanup:

    if (decInfo->fptr_stego_image != NULL)
    {
        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;
    }

    if (decInfo->fptr_output != NULL)
    {
        fclose(decInfo->fptr_output);
        decInfo->fptr_output = NULL;
    }

    return status;
}
