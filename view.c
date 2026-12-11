#include<stdio.h>
#include<string.h>
void view_mp3_tags(char *file_name)
{
    FILE *fp;
    fp=fopen(file_name,"rb");

    if(fp==NULL)
    {
        printf("ERROR: Unable to open file\n");
        return;
    }

    printf("File opened successfully\n");

    fseek(fp,10,SEEK_SET);
    for(int i=0;i<6;i++)
    {
        char frame_id[5];
        fread(frame_id,1,4,fp);

        frame_id[4]='\0';//T I T 2 \0
        printf("Frame ID: %s\n",frame_id);
        unsigned char size[4];
        fread(size,1,4,fp);
        int frame_size;
        frame_size=(size[0]<<24)|(size[1]<<16)|(size[2]<<8)|size[3];
        fseek(fp,2,SEEK_CUR);
        fseek(fp, 1, SEEK_CUR);

        //Read frame text
        char data[100];
        int text_size=frame_size-1;
        if(text_size>99)
        {
            text_size=99;
        }
        fread(data,1,text_size,fp);
        data[text_size]='\0';
        if(strcmp(frame_id,"TIT2")==0)
        {
            printf("Title: %s\n",data);
        }

        else if(strcmp(frame_id,"TPE1")==0)
        {
            printf("Artist: %s\n",data);
        }
        else if(strcmp(frame_id,"TALB")==0)
        {
            printf("Album: %s\n",data);
        }
        else if(strcmp(frame_id,"TYER")==0)
        {
            printf("Year: %s\n",data);
        }
        else if(strcmp(frame_id,"TCON")==0)
        {
            printf("Genre: %s\n",data);
        }
        else if(strcmp(frame_id,"COMM")==0)
        {
            printf("Comment: %s\n",data);
        }
        
        
        fseek(fp,frame_size-1-text_size,SEEK_CUR);
    }
    
    fclose(fp);
}