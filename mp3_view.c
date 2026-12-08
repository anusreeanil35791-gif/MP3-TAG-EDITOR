#include "mp3_header.h"


void view(struct MP3 *mp3)
{
    // open the file in read mode
    mp3->org_mp3_fptr=fopen(mp3->mp3_filename,"rb");

    // print the top msg
    printf("------------------------------------------------------------------------------\n");
    printf("MP3 TAG READER AND EDITOR FOR THE ID3v2\n");
    printf("------------------------------------------------------------------------------\n");
    fseek(mp3->org_mp3_fptr,10,SEEK_SET);
    for(int i=0;i<6;i++)
    {
        // reading first tag
        char tag[5]={0};
        fread(tag,1,4,mp3->org_mp3_fptr);
        tag[4]='\0';
          
        //reading size of the content
        int size_of_content;
        fread(&size_of_content,sizeof(int),1,mp3->org_mp3_fptr);
        toggle_endianess(&size_of_content);

        // skip flag and first char of content which is '\0'
        fseek(mp3->org_mp3_fptr,3,SEEK_CUR);
          
        // print tag name 
        char *tag_name;
        tag_name=tag_to_name(tag);
        printf("%-15s -   ",tag_name);

        // print tag data
        print_tag_data(mp3->org_mp3_fptr,size_of_content);
        printf("\n");
    }
    printf("------------------------------------------------------------------------------\n");
    fclose(mp3->org_mp3_fptr);
    return;
}






