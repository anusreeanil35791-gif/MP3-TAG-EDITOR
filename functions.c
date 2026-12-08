#include "mp3_header.h"

int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    if( argc == 1 )
    {
	printusage();
	return 0;
    }

    if( (strcmp(argv[1], "--help") == 0) )
    {
	printf("------------------------------->HELP<-----------------------------------------\n");
	printf("1. -v -> to view mp3 file contents\n");
	printf("2. -e -> to edit mp3 file contents\n");
	printf("\t\t2.1. -t -> to edit song title\n");
	printf("\t\t2.2. -a -> to edit artist name\n");
	printf("\t\t2.3. -A -> to edit album name\n");
	printf("\t\t2.4. -y -> to edit year\n");
	printf("\t\t2.5. -m -> to edit content\n");
	printf("\t\t2.6. -c -> to edit comment\n");
	printf("------------------------------------------------------------------------------\n");
	return 0; 
    }

    if(!strcmp(argv[1], "-v"))
    {
	// Do the necessary validation
	if (argc<3||argc>3)
	{
		printusage();
		return 0;
	}
	if(!(strstr(argv[2],".mp3")))
	{
		printusage();
		return 0;
	}
	mp3->mp3_filename=argv[2];
	return VIEW;
    }
    
    if(!strcmp(argv[1], "-e"))
    {
	
	// Do the necessary validation
	if (argc<5||argc>5)
	{
		printusage();
		return 0;
	}
	if(!(strstr(argv[4],".mp3")))
	{
		printusage();
		return 0;
	}
	mp3->mp3_filename=argv[4];
	return EDIT;
    }
	printusage();
	return 0;
}


char* tag_to_name(char *tag)
{
	char *og_tag[]={"TIT2","TPE1","TALB","TYER","TCON","COMM"};
	char *tag_name[]={"Title","Artist","Album","Year","Content","Comment"};
	for(int i=0;i<6;i++)
	{
		if(strcmp(tag,og_tag[i])==0)
		{
			return tag_name[i];
			
			break;
		}
	}
	return tag;
}

void print_tag_data(FILE * org_mp3_fptr,int size)
{
    char ch;
    for(int i=0;i<size-1;i++)
    {
        fread(&ch,1,1,org_mp3_fptr);
        printf("%c",ch);
    }
    
}

void toggle_endianess(int *size)
{
	char *ptr =(char*)size;
	char temp;
	for(int i=0;i<2;i++)
	{
		temp=ptr[i];
		ptr[i]=ptr[3-i];
		ptr[3-i]=temp;
	}
}

// return corresponding tag name from argument 
char* mod_tag(char *arg)
{
    char *og_tag[]={"TIT2","TPE1","TALB","TYER","TCON","COMM"};
	char *arg_name[]={"-t","-a","-A","-y","-m","-c"};
    char *modify_tag;
	for(int i=0;i<6;i++)
	{
		if(strcmp(arg,arg_name[i])==0)
		{
			modify_tag=og_tag[i];
			break;
		}
	}

	return modify_tag;
}

void printusage()
{
	printf("------------------------------------------------------------------------------\n");
	printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
	printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
	printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
	printf("To get help pass like : ./a.out --help\n");
	printf("------------------------------------------------------------------------------\n");
}