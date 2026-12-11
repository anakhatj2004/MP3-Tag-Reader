#include <stdio.h>
#include<string.h>
#include<stdlib.h>

void edit_mp3_tag(char *file_name, char *selected_id, char *new_text)
{
    FILE *src;
    FILE *temp;

    src = fopen(file_name, "rb");
    if (src == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return;
    }

    temp = fopen("temp.mp3", "wb");

    if (temp == NULL)
    {
        printf("ERROR: Unable to create temporary file\n");
        fclose(src);
        return;
    }

    printf("Source file opened successfully\n");
    printf("Temporary file created successfully\n");
    

    char header[10];
    fread(header,1,10,src);
    fwrite(header,1,10,temp);
    printf("Header copied successfully\n");

    
    for(int i = 0; i < 6; i++)
    {    
        
        char frame_id[5];

        fread(frame_id, 1, 4, src);

        frame_id[4] = '\0';

       
        unsigned char size[4];

        fread(size, 1, 4, src);


        int frame_size;

        frame_size = (size[0] << 24) | (size[1] << 16) | (size[2] << 8) | size[3];

       
        unsigned char flags[2];

        fread(flags, 1, 2, src);


        printf("Frame ID: %s\n", frame_id);
        printf("Frame Size: %d\n", frame_size);
        
        if(strcmp(frame_id, selected_id)==0)
        {
            printf("Selected frame found\n");
            int new_size=strlen(new_text)+1;
            printf("New Frame Size: %d\n",new_size);
            fwrite(frame_id,1,4,temp);
            unsigned char new_size_bytes[4];
            
            new_size_bytes[0]=(new_size>>24) & 0xFF;
            new_size_bytes[1]=(new_size>>16) & 0xFF;
            new_size_bytes[2]=(new_size>>8) & 0xFF;
            new_size_bytes[3]=new_size & 0xFF;

            fwrite(new_size_bytes,1,4,temp);
            fwrite(flags, 1, 2, temp);

            unsigned char encoding=0;

            fwrite(&encoding,1,1,temp);
            fwrite(new_text,1,strlen(new_text),temp);
            
            fseek(src, frame_size,SEEK_CUR);
        }
        else
        {
            char *data=malloc(frame_size);

            fread(data,1,frame_size,src);
           
            fwrite(frame_id,1,4,temp);
            fwrite(size,1,4,temp);
            fwrite(flags,1,2,temp);
            fwrite(data,1,frame_size,temp);

            free(data);
        }
            
    }
    char ch;
    while(fread(&ch,1,1,src)==1)
    {
        fwrite(&ch,1,1,temp);
    }


    fclose(src);
    fclose(temp);

    remove(file_name);

    if(rename("temp.mp3", file_name)==0)
    {
        printf("MP3 file updated successfully\n");
    }
    else
    {
        printf("ERROR: Unable to rename temporary file\n");
    }
}