#include<stdio.h>
#include<string.h>
#include"header.h"

// main: program entry, dispatches `view` or `edit` based on command-line flags
int main(int c, char* arr[]){
    if(c<3){
        printf("Error: Invalid number of arguments.\n");
        printf("Usage: %s <filename.mp3> -v | -e | -h\n", arr[0]);
        printf("Run '%s <filename.mp3> -h' for more information.\n", arr[0]);
        return 1; 
    }
    char* flag = arr[2];
    char* filename = arr[1];
    // sscanf(arr[2],"%s",flag);
    // printf("%s",flag);
    if(strcasecmp(flag,"-v")==0){
        // printf("%s\n",filename);
        view(filename);
    }
    else if(strcasecmp(flag,"-e")==0){
        if(c<5){
            printf(  "Error: Missing arguments for edit operation.\n");
            printf(  "Format: %s <filename.mp3> -e <Tag_flag> \"New_Value\"\n", arr[0]);
            return 1;
        }
        char* sel = arr[3];
        char* new = arr[4];
        edit(filename, sel, new);
    }
    else if(strcasecmp(flag,"-h")==0){
        printf("--------------------------------------------------------\n");
        printf("               MP3 TAG READER & EDITOR                  \n");
        printf("--------------------------------------------------------\n");
        printf("USAGE:\n");
        printf("  View Tags: %s <filename.mp3> -v\n", arr[0]);
        printf("  Edit Tags: %s <filename.mp3> -e <Tag_flag> \"Value\"\n", arr[0]);
        printf("  Help Menu: %s <filename.mp3> -h\n", arr[0]);
        printf("\n");
        printf("TAG FLAGS (For Editing):\n");
        printf("  -t  : Modify Title\n");
        printf("  -a  : Modify Artist\n");
        printf("  -A  : Modify Album\n");
        printf("  -y  : Modify Year\n");
        printf("  -g  : Modify Genre\n");
        printf("  -c  : Modify Comment\n");
        printf("\n");
        printf("EXAMPLE:\n");
        printf("  %s sample.mp3 -e -g \"Pop\"\n", arr[0]);
        printf("--------------------------------------------------------\n");
    }
    else{
        printf("Error: Unknown flag '%s'\n", flag);
        printf("Available flags:\n");
        printf("  -v : View MP3 tags\n");
        printf("  -e : Edit MP3 tags\n");
        printf("  -h : Help menu\n");
        printf("Run '%s %s -h' for detailed usage instructions.\n", arr[0], filename);
        return 1;
    }
    return 0;
}