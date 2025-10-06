#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<stdbool.h>
#include<fcntl.h>
#include<unistd.h>

#define BUFFER_SIZE 256

int main(int argc, char *argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <key> <file> \n", argv[0]);
        return 1;
    }else if(argc==3){
        int fd = open(argv[2], O_RDONLY);
        char buffer[BUFFER_SIZE]; // fixed-size stack buffer
        char Matches[BUFFER_SIZE];
        ssize_t bytesRead;
        bool found = false;
        
        if (fd == -1) {
            perror(argv[2]);
            return 1;
        }
        // printf("Enable: ");
        while ((bytesRead = read(fd, buffer, BUFFER_SIZE)) > 0) {
            for (ssize_t i = 0; i < bytesRead; i++) {
                if (buffer[i] == '\n' || buffer[i] == '\0') {
                    i++;
                    for(size_t j=0;j<strlen(argv[1]);j++){
                        if(buffer[i]==argv[1][j]){
                        //found true
                        //printf("%s\n",buffer);
                        }else{
                            continue;
                        }
                    }
                    i++;
                    if (buffer[i] == '\n' || buffer[i] == '\0') {
                        found=true;
                    }else{
                        bool isInMatches = false;
                        for(size_t k=0;k<strlen(Matches);k++){
                            if(buffer[i]==Matches[k]){
                                isInMatches=true;
                                break;
                            }
                        }
                        if(!isInMatches){
                            Matches[strlen(Matches)]=buffer[i];
                        }
                        // Matches[strlen(Matches)]=buffer[i];
                        // printf("%c\n",buffer[i]);
                    }
                }
            }
        
        }
        if(found){
            printf("Found: %s\n",argv[1]);
        }
        if(strlen(Matches)>0){
            printf("Enable: %s\n",Matches);
        }else{
            printf("Not found\n");
        }

        close(fd);
    }
}