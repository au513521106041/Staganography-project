#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);        //first 14 bytes for header and next  4 bytes 18 starting for width to 22 and 22 to 26 for height

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;      //3 for RGB
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);  
    return ftell(fptr);
}


/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");        //any error
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);   //fprintf for file printf

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    printf("Encode open files suucessfully executed\n");
    // No failure return e_success
    return e_success;
}


Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    
    /*First condition --> chech the .bmp present or not(arg[2])
        ->True 
            ->store the file in src_image_fname varialble
        ->False
            ->return e_failure;*/
    if(!strcasestr(argv[2],".bmp"))
    {
        printf("argv[2] Must be an .bmp");
        return e_failure;
    }
    encInfo->src_image_fname=argv[2];
            

    /*second condition -> check the extension based my idea like(if,array)(like:".txt",".c",".sh")
        ->True
            ->store the file in secret_fname varible;
        ->False
            ->return e_failue*/

    char *arr[3]={".txt",".c",".sh"};
    int found=0;
    for(int i=0;i<3;i++)
    {
        if(strcasestr(argv[3],arr[i]))
        {
            encInfo->secret_fname=argv[3];
            found=1;
            break;
        }   
    }
    if(!found)
    {
        printf(".txt,.c,.sh is not found");
        return e_failure;
    }           


    /*Third cond->check the arg[4] is not NULL or not
        ->True 
            check the .bmp present or not (arg[4])
            ->True
            ->store the file in stego_image_fname variable
            ->False
            ->return e_failue;
        ->False
            store the default file name in stago_image_fname  variable
                stego_image_fname="stego.bmp"*/
    if(argv[4])
        {
            if(!strcasestr(argv[4],".bmp"))
            {
                printf(".bmp is not present");
                return e_failure;

            }
            encInfo->stego_image_fname=argv[4];
        }
    else
            {
                encInfo->stego_image_fname="stegno.bmp";  
            }
    printf("Read and Validation completed successfully\n");
    return e_success; 
}

Status check_capacity(EncodeInfo *encInfo)
{
   encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);     //this for image capacity in sorce image
   encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);               //this for file size for secret image
   if(encInfo->image_capacity < encInfo->size_secret_file *8+54)                //8 for one byte 54 for header
    {
        printf("Image is not enough space\n");
        return e_failure;
    }
    else
    {
        printf("Checking capacity is successfully executed\n");
        return e_success;
    }

}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
      rewind(fptr_src_image);
      rewind(fptr_dest_image);             //beautiful.bmp  //sources image //rewind is used to zero the file
      char buffer[54];                     //header=54 bytes
      fread(buffer,54,1,fptr_src_image);   // header=buffer //byte by byte collect // /read a data from one file and stored in another file/
      fwrite(buffer,54,1,fptr_dest_image);  //here write a data from the another file getting
      printf("copy bmp header is successfully executed\n");
      return e_success;
}



Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++)  
    {
        image_buffer[i]=image_buffer[i] & ~1;   //clear the lsb of image_buffer
        unsigned char get=data & (1<<(7-i));    //get the MSB 1 bit from data
        get=(get >> (7-i));                     //shift the 1 bit of data to lsb side
        image_buffer[i]=image_buffer[i] | get;  //merge the both data
    }
    return e_success;
}

Status encode_size_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<32;i++)  
    {
        image_buffer[i]=image_buffer[i] & ~1;   //clear the lsb of image_buffer
        unsigned char get=data & (1<<(31-i));    //get the MSB 1 bit front data
        get=(get >> (31-i));                     //shift the 1 bit of data to lsb side
        image_buffer[i]=image_buffer[i] | get;  //merge the both data
    }
    return e_success;
}



Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8];
    for(int i=0 ; i < size ; i++)       //loop for how many leters include in the secret file
    {
        fread(buffer,1,8,fptr_src_image);                  //8byte read from src image
        encode_byte_to_lsb(data[i],buffer);               //encode via lsb
        fwrite(buffer,1,8,fptr_stego_image);             //include the 8 bytes into dest file or stagno file
    }
    return e_success;
}


Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
  if(encode_data_to_image((char*)magic_string,strlen(magic_string),encInfo->fptr_src_image,encInfo->fptr_stego_image)!=e_success)
  {
    return e_failure;
  }
}



//this file for encode the externsion like .txt,.png to stego image
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char extn_len=strlen(file_extn);
    if(encode_data_to_image(&extn_len,1,encInfo->fptr_src_image,encInfo->fptr_stego_image)!=e_success)
    {
        return e_failure;
    }

    //encode each chararcter of the exten
    if(encode_data_to_image((char*)file_extn,extn_len,encInfo->fptr_src_image,encInfo->fptr_stego_image)!=e_success)
    {
        return e_failure;
    }
    printf("Encod data to image completed successfully\n");
    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    rewind(encInfo->fptr_secret);
    while(fread(&ch,1,1,encInfo->fptr_secret)>0)
    {
        if(encode_data_to_image(&ch,1,encInfo->fptr_src_image,encInfo->fptr_stego_image)!=e_success)
        {
            printf("secret file not encoding");
            return e_failure;
        }
    }
    printf("Encode secret file data completed successfully\n");
    return e_success;
}

/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)         //assume file size 1000
{
     char size[32];
     for(int i=0;i<32;i++)
     {
        size[i]=(file_size)>>(31-i)&1;
     }
     return encode_data_to_image(size,32,encInfo->fptr_src_image,encInfo->fptr_stego_image);
}



Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;                            //read one by one data
    while(fread(&ch,1,1,fptr_src))      //loop run end with zero taken one by one byte from src to ch
    {
        fwrite(&ch,1,1,fptr_dest);      //write ch to dest
    }
    printf("Cpoy remaining data completed successfully\n");
     return e_success;
}


/* Perform the encoding */
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo)!=e_success)
    {
        return e_failure;
    }
    if(check_capacity(encInfo)!=e_success)
    { 
        return e_failure;
    }
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image)!=e_success)
    {
        return e_failure;
    }
    if(encode_magic_string("#*",encInfo)!=e_success)
    {
        return e_failure;
    }
        // Extract file extension from secret file name
    char *file_ext = strrchr(encInfo->secret_fname, '.');       //strrchr for last occurence character
    if (!file_ext)
    {
        printf("Secret file has no extension\n");
        return e_failure;
    }

    if (encode_secret_file_extn(file_ext, encInfo) != e_success)
    {
        return e_failure;
    }

    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
    {
        return e_failure;
    }
    

    if (encode_secret_file_data(encInfo) != e_success)
    {
        return e_failure;
    }
    

    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        return e_failure;
    }
    
    printf("Do encoding is successfully executed\n");
    return e_success;
}




 