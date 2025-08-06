#include <stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) != e_success) 
    {
        return e_failure;
    }

    if (Skip_bmp_header(decInfo->fptr_stego_image) != e_success)
    {
        return e_failure;
    }

    if (decode_magic_string(decInfo) != e_success) 
    {
        return e_failure;
    }

    if (decode_secret_file_extn(decInfo) != e_success) 
    {
        return e_failure;
    }

    if (decode_secret_file_size(decInfo) != e_success) 
    {
        return e_failure;
    }

    if (decode_secret_file_data(decInfo) != e_success) 
    {
        return e_failure;
    }

    printf("Decoding completed successfully.\n");
    return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
 {
    if (!strcasestr(argv[2], ".bmp"))               //.bmp present are not
    {
        fprintf(stderr, "Error: %s must be a .bmp file\n", argv[2]);
        return e_failure;
    }
    decInfo->stego_image_fname = argv[2];           //store in arg 2

    if (argv[3]) 
    {
    decInfo->output_fname = argv[3];               
    }
    else 
    {
        decInfo->output_fname = "decode_secret";
    }
    printf("Decoding read and validate completed successfully.\n");
    return e_success;
}

/*Get file pointers for i/p o/p files*/
Status open_decode_files(DecodeInfo *decInfo) 
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");        //open the stego image in read mode
    if (!decInfo->fptr_stego_image) 
    { 
        perror("Opening stego image");
        return e_failure;
    }

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");          //write in the output image
    if (!decInfo->fptr_output) 
    {
        perror("Opening output file"); 
        fclose(decInfo->fptr_stego_image);
        return e_failure; 
    }
    printf("open decode files completed successfully.\n");

    return e_success;
}
/*Skip bmp image header */
Status Skip_bmp_header(FILE *fptr_stego_image)
{
    if(fseek(fptr_stego_image,54,SEEK_SET)!=e_success)      //skip the bmp heade because we need to decode 
    {
        return e_failure;
    }
    printf("Skip bmp completed successfully.\n");
    return e_success;
}
/* Decode a byte from LSBs of 8 image bytes */
Status decode_byte_from_lsb(char *image_buffer, char *data) {
    *data = 0;
    for (int i = 0; i < 8; i++) {
        *data <<= 1;                                //0000 0000 << 1 =0000 0000
        *data |= (image_buffer[i] & 1);             
    }
    return e_success;
}

Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
    char buffer[8];
    for (int i = 0; i < size; i++)
    {
        if (fread(buffer, 1, 8, fptr_stego_image) != 8)     //read the 8 bytes form the stego image and store it to buffer
            return e_failure;
        decode_byte_from_lsb(buffer, &data[i]);     //decode the byte from lsb
    }
    return e_success;
}
 
/* Store Magic String */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char mag_str[3];
    if(decode_data_from_image(mag_str,2,decInfo->fptr_stego_image)!=e_success)  //decode the magic string 
    {
        return e_failure;
    }
    mag_str[2]='\0';
    if(strcmp(mag_str,"#*")!=0)         //if magic string equal then magic string success
    {
        printf("Does not match magic string");
        return e_failure;
    }
    printf("Decoding magic string completed successfully.\n");
    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char extn_len;
    if (decode_data_from_image(&extn_len, 1, decInfo->fptr_stego_image) != e_success)   //decode secret file ext 
    {
        return e_failure;
    }

    if (decode_data_from_image(decInfo->extn_secret_file, extn_len, decInfo->fptr_stego_image) != e_success)
    {
        return e_failure;
    }

    decInfo->extn_secret_file[extn_len] = '\0';
    printf("Decode secret file extn completed successfully.\n");
    return e_success;
    
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    unsigned char bit_buff[32];
    unsigned int size=0;
    if(decode_data_from_image((char*)bit_buff,32,decInfo->fptr_stego_image)!= e_success)
    {
        return e_failure;
    }
    //reconstruct the file to size
    for(int i=0;i<32;i++)
    {
        size<<=1;
        size|=bit_buff[i]&1;
    }
    decInfo->size_secret_file=size;
    printf("Decode file size : %u",size);
    printf("Decoding data from image completed successfully.\n");
    return e_success;


}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;
    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        if (decode_data_from_image(&ch, 1, decInfo->fptr_stego_image) != e_success)
            return e_failure;
        fputc(ch, decInfo->fptr_output);
    }
    printf("Decoding secret file data completed successfully.\n");
    return e_success;
}
