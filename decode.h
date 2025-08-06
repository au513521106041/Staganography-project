#ifndef DECODE_H
#define DECODE_H

#include "types.h"       //contains user defined types

typedef struct DecodeInfo
{
    /* Stego Image Info*/
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char image_buffer[8];

    /*Output File Info*/
    char *output_fname;
    FILE *fptr_output;
    int ext_size;
    char extn_secret_file[4];
    long size_secret_file;

}DecodeInfo;

/*Decoding Function protype*/

/* Read and validate Decode args from argv */                       
Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo); 

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo); 

/*Get file pointers for i/p o/p files*/
Status open_decode_files(DecodeInfo *decInfo);

/*Skip bmp image header */
Status Skip_bmp_header(FILE *fptr_stego_image);

/* Decode function, which does the real Decoding */
Status decode_data_from_image(char *data, int size,FILE *fptr_stego_image);   

/* decode a byte into LSB of image data array */
Status decode_byte_from_lsb(char *image_buffer,char *data);

/* Store Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

/* decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);     

/* decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);            

/* decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);



#endif




