#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"header.h"

// view: display common MP3 tag fields (Title, Artist, Album, Year, Genre, Comment) from `filename`
void view(const char* filename){
    FILE* fptr = fopen(filename,"r");
    if(fptr==NULL){
         printf("Error : File Not Found\n");
        exit(0);
    }
    fseek(fptr,10,SEEK_SET);
    char* tag[6]={"TIT2","TPE1","TALB","TYER","TCON","COMM"};
    char* info[6]={"Title","Artist","Album","Year","Genre","Comment"};
    int cnt = 0;
    while(cnt < 6){
        char t[5];
        fread(t, 1, 4, fptr);
        t[4] = '\0';
        char f = 1;
        for(int i=0; i<6; i++){
            if(strcmp(t,tag[i])==0){
                cnt++;
                f=0;
                unsigned int size = 0;
                fread(&size, 1, 4, fptr);
                size = ((size & 0x000000FF) << 24) |  ((size & 0x0000FF00) << 8)  |  ((size & 0x00FF0000) >> 8)  |  ((size & 0xFF000000) >> 24);
                // printf("%u\n",size);
                char out[size];
                fseek(fptr,3,SEEK_CUR);
                fread(out, 1, size-1, fptr);
                out[size-1] = 0;
                printf("%s : %s\n", info[i], out);
            }
        }
        if(f){
            unsigned int size = 0;
            fread(&size, 1, 4, fptr);
            size = ((size & 0x000000FF) << 24) |  ((size & 0x0000FF00) << 8)  |  ((size & 0x00FF0000) >> 8)  |  ((size & 0xFF000000) >> 24);
            fseek(fptr,size+2,SEEK_CUR);
        }

    }
    
    // printf("Output: %s",out);
    fclose(fptr);
}