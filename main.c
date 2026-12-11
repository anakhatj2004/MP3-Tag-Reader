#include<stdio.h>
#include<string.h>
#include"mp3.h"

int main(int argc,char *argv[])
{

    if(argc < 2)
    {
        printf("ERROR: Insufficient arguments\n");
        return 0;
    }
    if(strcmp(argv[1],"-h")==0 || strcmp(argv[1],"-help")==0)
    {
      
        printf("MP3 Tag Reader and Editor\n");
        printf("\n");
        printf("Usage:\n");
        printf("./a.out -h\n");
        printf("./a.out -v <mp3 file>\n");
        printf("./a.out -e <mp3 file> <option> <new value>\n");
        printf("\n");
        printf("View:\n");
        printf("-v    View MP3 tag information\n");
        printf("\n");
        printf("Edit:\n");
        printf("-t    Edit Title\n");
        printf("-A    Edit Artist\n");
        printf("-a    Edit Album\n");
        printf("-y    Edit Year\n");
        printf("-C    Edit Comment\n");
        printf("-c    Edit Genre\n");
    }
    else if(strcmp(argv[1],"-v")==0)
    {
        if(argc !=3)
        {
            printf("Invalid arguments for view\n");
            return 0;
        }
        view_mp3_tags(argv[2]);
        
    }
    else if(strcmp(argv[1],"-e")==0)
    {
        if(argc<5)
        {
            printf("Invalid arguments for edit\n");
            return 0;
        }
        char *frame_id;

        if(strcmp(argv[3], "-t")==0)
        {
            frame_id="TIT2";
        }
        else if(strcmp(argv[3], "-A")==0)
        {
            frame_id="TPE1";
        }
        else if(strcmp(argv[3], "-a")==0)
        {
            frame_id="TALB";
        }
        else if(strcmp(argv[3], "-y")==0)
        {
            frame_id="TYER";
        }
        else if(strcmp(argv[3], "-C")==0)
        {
            frame_id="COMM";
        }
        else if(strcmp(argv[3], "-c")==0)
        {
            frame_id="TCON";
        }
        else
        {
            printf("Invalid edit option\n");
            return 0;
        }

        char new_text[100];
        strcpy(new_text,argv[4]);

        for(int i=5;i<argc;i++)
        {
            strcat(new_text," ");
            strcat(new_text,argv[i]);
        }
        edit_mp3_tag(argv[2],frame_id,new_text);
    }
    else
    {
        printf("ERROR: Invalid option\n");
        
    }
    
    return 0;
}