#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "common.h"

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (strstr(argv[2], ".bmp") == NULL)
    {
        return e_failure;
    }

    if (strstr(argv[3], ".txt") == NULL)
    {
        return e_failure;
    }

    if (strstr(argv[4], ".bmp") == NULL)
    {
        return e_failure;
    }

    encInfo->src_image_fname = argv[2];
    encInfo->secret_fname = argv[3];
    encInfo->stego_image_fname = argv[4];

    return e_success;
}

Status check_bmp_file(FILE *fptr)
{
    char signature[2];

    rewind(fptr);

    if (fread(signature, 1, 2, fptr) != 2)
    {
        return e_failure;
    }

    if (signature[0] == 'B' && signature[1] == 'M')
    {
        return e_success;
    }

    return e_failure;
}

uint get_image_size_for_bmp(FILE *fptr)
{
    uint width, height;

    fseek(fptr, 18, SEEK_SET);

    fread(&width, sizeof(uint), 1, fptr);
    fread(&height, sizeof(uint), 1, fptr);

    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);

    uint size = ftell(fptr);

    rewind(fptr);

    return size;
}

Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {
        return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");

    if (encInfo->fptr_secret == NULL)
    {
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
        return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);

        encInfo->fptr_src_image = NULL;
        encInfo->fptr_secret = NULL;

        return e_failure;
    }

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    uint image_capacity;
    uint secret_size;
    uint required_bits;

    image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    secret_size = get_file_size(encInfo->fptr_secret);

    required_bits = (strlen(MAGIC_STRING) + sizeof(uint) + secret_size) * 8;

    if (image_capacity >= required_bits)
    {
        return e_success;
    }

    return e_failure;
}

Status copy_bmp_header(FILE *fptr_src, FILE *fptr_dest)
{
    unsigned char header[54];

    rewind(fptr_src);

    if (fread(header, 1, 54, fptr_src) != 54)
    {
        return e_failure;
    }

    if (fwrite(header, 1, 54, fptr_dest) != 54)
    {
        return e_failure;
    }

    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    unsigned char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), fptr_src)) > 0)
    {
        if (fwrite(buffer, 1, bytes_read, fptr_dest) != bytes_read)
        {
            return e_failure;
        }
    }

    if (ferror(fptr_src))
    {
        return e_failure;
    }

    return e_success;
}
Status encode_byte_to_lsb(unsigned char data, FILE *fptr_src, FILE *fptr_dest)
{
    unsigned char image_buffer[8];

    if (fread(image_buffer, 1, 8, fptr_src) != 8)
    {
        return e_failure;
    }

    for (int i = 0; i < 8; i++)
    {
        unsigned char bit = (data >> (7 - i)) & 1;

        image_buffer[i] = (image_buffer[i] & 0xFE) | bit;
    }

    if (fwrite(image_buffer, 1, 8, fptr_dest) != 8)
    {
        return e_failure;
    }

    return e_success;
}
Status encode_size_to_lsb(uint size, FILE *fptr_src, FILE *fptr_dest)
{
    unsigned char image_buffer[32];

    if (fread(image_buffer, 1, 32, fptr_src) != 32)
    {
        return e_failure;
    }

    for (int i = 0; i < 32; i++)
    {
        unsigned char bit = (size >> (31 - i)) & 1;

        image_buffer[i] = (image_buffer[i] & 0xFE) | bit;
    }

    if (fwrite(image_buffer, 1, 32, fptr_dest) != 32)
    {
        return e_failure;
    }

    return e_success;
}
Status encode_magic_string(const char *magic_string, FILE *fptr_src, FILE *fptr_dest)
{
    for (int i = 0; magic_string[i] != '\0'; i++)
    {
        if (encode_byte_to_lsb((unsigned char)magic_string[i],
                               fptr_src, fptr_dest) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    int ch;

    while ((ch = fgetc(encInfo->fptr_secret)) != EOF)
    {
        if (encode_byte_to_lsb((unsigned char)ch,
                               encInfo->fptr_src_image,
                               encInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    uint secret_size;
    Status status = e_failure;

    // Step 1: Open all required files
    if (open_files(encInfo) == e_failure)
    {
        printf("Error opening files.\n");
        goto cleanup;
    }

    // Step 2: Check BMP image
    if (check_bmp_file(encInfo->fptr_src_image) == e_failure)
    {
        printf("Invalid BMP image.\n");
        goto cleanup;
    }

    // Step 3: Check image capacity
    if (check_capacity(encInfo) == e_failure)
    {
        printf("Image does not have enough capacity.\n");
        goto cleanup;
    }

    // Step 4: Get secret file size
    secret_size = get_file_size(encInfo->fptr_secret);

    // Step 5: Copy BMP header
    if (copy_bmp_header(encInfo->fptr_src_image,
                        encInfo->fptr_stego_image) == e_failure)
    {
        goto cleanup;
    }

    // Step 6: Encode magic string
    if (encode_magic_string(MAGIC_STRING,
                            encInfo->fptr_src_image,
                            encInfo->fptr_stego_image) == e_failure)
    {
        goto cleanup;
    }

    // Step 7: Encode secret file size
    if (encode_size_to_lsb(secret_size,
                           encInfo->fptr_src_image,
                           encInfo->fptr_stego_image) == e_failure)
    {
        goto cleanup;
    }

    // Step 8: Encode secret file contents
    if (encode_secret_file_data(encInfo) == e_failure)
    {
        goto cleanup;
    }

    // Step 9: Copy remaining image data
    if (copy_remaining_img_data(encInfo->fptr_src_image,
                                encInfo->fptr_stego_image) == e_failure)
    {
        goto cleanup;
    }

    status = e_success;

cleanup:

    if (encInfo->fptr_src_image != NULL)
        fclose(encInfo->fptr_src_image);

    if (encInfo->fptr_secret != NULL)
        fclose(encInfo->fptr_secret);

    if (encInfo->fptr_stego_image != NULL)
        fclose(encInfo->fptr_stego_image);

    return status;
}

