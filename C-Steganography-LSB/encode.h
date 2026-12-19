#ifndef ENCODE_H
#define ENCODE_H

#include <stdio.h>
#include "types.h"

typedef struct
{
    char *secret_fname;
    char *stego_image_fname;
    char *src_image_fname;
    FILE *fptr_secret;
    FILE *fptr_src_image;
    FILE *fptr_stego_image;

} EncodeInfo;

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);

Status do_encoding(EncodeInfo *encInfo);

#endif