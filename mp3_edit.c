#include "mp3_header.h"

void edit(struct MP3 *mp3,char *argv[])
{
    printf("------------------------------------------------------------------------------\n");
    printf("Selected edit mode\n");
    printf("------------------------------------------------------------------------------\n");
    
    // open sample.mp3 in read mode
    mp3->org_mp3_fptr=fopen(mp3->mp3_filename,"rb");
    // open temp.mp3 in read mode
    mp3->dup_mp3_fptr=fopen("temp.mp3","wb");
    // read 10 bytes of header from org to dup 
    char buffer[10];
    fread(buffer,1,10,mp3->org_mp3_fptr);
    fwrite(buffer,1,10,mp3->dup_mp3_fptr);
    char *modify_tag;
    modify_tag=mod_tag(argv[2]);
    for (int i=0;i<6;i++)
    {
        // read 4 bytes of tag
        char tag[5]={0};
        fread(tag,1,4,mp3->org_mp3_fptr);
        fwrite(tag,1,4,mp3->dup_mp3_fptr);
        
        
        // compare tag with the modify tag
        if(strcmp(tag,modify_tag)==0)
        {
            char *tag_name;
            tag_name=tag_to_name(tag);
            printf("Selecting %s change option\n",tag_name);
            printf("------------------------------------------------------------------------------\n");
            // read frame size from dup
            int frame_size;
            fread(&frame_size,sizeof(int),1,mp3->org_mp3_fptr);
            // coverting BE to LE
            toggle_endianess(&frame_size);

            // get new frame size of new name
            int new_framesize=strlen(argv[3])+1;
            // coverting LE to BE
            toggle_endianess(&new_framesize);
            // write the new framesize to dup
            fwrite(&new_framesize,sizeof(int),1,mp3->dup_mp3_fptr);

            
            // read and write flag from org to dup
            char flag[3];
            fread(&flag,sizeof(char),3,mp3->org_mp3_fptr);
            fwrite(&flag,sizeof(char),3,mp3->dup_mp3_fptr);

            // skip the frame content in org 
            fseek(mp3->org_mp3_fptr,frame_size-1,SEEK_CUR);
            // write new contebt to dup
            fwrite(argv[3],sizeof(char),strlen(argv[3]),mp3->dup_mp3_fptr);


            printf("%-15s :  %s\n",tag_name,argv[3]);
            printf("------------------------------------------------------------------------------\n");
            printf("%s changed successfully\n",tag_name);
            printf("------------------------------------------------------------------------------\n");
            break;  
        }
        else
        {
            int framesize;
            fread(&framesize,sizeof(int),1,mp3->org_mp3_fptr);
            fwrite(&framesize,sizeof(int),1,mp3->dup_mp3_fptr);

            char flag[3];
            fread(&flag,sizeof(char),3,mp3->org_mp3_fptr);
            fwrite(&flag,sizeof(char),3,mp3->dup_mp3_fptr);

            toggle_endianess(&framesize);

            char frame_content[framesize-1];
            fread(&frame_content,sizeof(char),framesize-1,mp3->org_mp3_fptr);
            fwrite(&frame_content,sizeof(char),framesize-1,mp3->dup_mp3_fptr);

        }

        

    }
    char rem_buffer;
    while(fread(&rem_buffer,sizeof(char),1,mp3->org_mp3_fptr)>0)
    {
        fwrite(&rem_buffer,sizeof(char),1,mp3->dup_mp3_fptr);   
    }
    fclose(mp3->org_mp3_fptr);
    fclose(mp3->dup_mp3_fptr);
    remove(mp3->mp3_filename);
    rename("temp.mp3",mp3->mp3_filename);
    
}

