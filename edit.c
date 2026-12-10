#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"header.h"

// edit: modify the specified MP3 tag in `filename` (flag `sel`) to `new`
void edit(const char* filename, const char* sel, const char* new){
    FILE* fptr = fopen(filename,"r");
    if(fptr==NULL){
        printf("Error : File Not Found\n");
        exit(0);
    }
    char* tag[6] = {"TIT2","TPE1","TALB","TYER","TCON","COMM"};
    char* Sel[6] = {"-t","-a","-A","-y","-g","-c"};
    char sTag[5] = {0};
    for(int i=0; i<6; i++){
        if(strcmp(sel,Sel[i])==0){
            strcpy(sTag,tag[i]);
        }
    }
    if(sTag[0]==0){
        printf("Error: Unknown tag flag to edit.\n"
                "Valid tag flags are:\n"
                "  -t    Title\n"
                "  -a    Artist\n"
                "  -A    Album\n"
                "  -y    Year\n"
                "  -g    Genre\n"
                "  -c    Comment\n");
        exit(1);
    }
    FILE* temp = fopen("temp.mp3","w");
    char* h = malloc(10);
    fread(h, 1, 10, fptr);
    fwrite(h, 1, 10, temp);
    free(h);

    char mod=0;
    do{
        char* t = malloc(5);
        int* s = malloc(4);
        char* f = malloc(3);
        fread(t, 4, 1, fptr);
        t[4] = 0;
        fwrite(t, 4, 1, temp);
        fread(s, 4, 1, fptr);
        fread(f, 3, 1, fptr);
        int size = ((*s & 0x000000FF) << 24) |  ((*s & 0x0000FF00) << 8)  |  ((*s & 0x00FF0000) >> 8)  |  ((*s & 0xFF000000) >> 24);

        if(strcmp(sTag,t)!=0){
            char* d = malloc(size);
            fwrite(s, 4, 1, temp);
            fwrite(f, 3, 1, temp);
            fread(d, size-1, 1, fptr);
            fwrite(d, size-1, 1, temp);
            free(d);
        }
        else{
            int nsize = strlen(new)+1;
            *s = ((nsize & 0x000000FF) << 24) |  ((nsize & 0x0000FF00) << 8)  |  ((nsize & 0x00FF0000) >> 8)  |  ((nsize & 0xFF000000) >> 24);
            fwrite(s, 4, 1, temp);
            fwrite(f, 3, 1, temp);
            fwrite(new, nsize-1, 1, temp);
            fseek(fptr, size-1, SEEK_CUR);
            // fread(t, 4, 1, fptr);
            // printf("%s",t);
            mod = 1;
        }
        free(t);
        free(s);
        free(f);  
    }
    while(mod==0);

    char buffer;
    while((fread(&buffer, 1, sizeof(buffer), fptr)) > 0) {
        fwrite(&buffer, 1, sizeof(buffer), temp);
    }

    fclose(fptr);
    fclose(temp);
    
    if (mod == 1) {
        remove(filename);
        rename("temp.mp3",filename);
    } else {
        remove("temp.mp3");
        printf("Notice: Tag not found in file. Modification skipped.\n");
    }
 
    
    // printf("Output: %s",out);
    
}