#include<stdio.h>
#include<string.h>
#include<stdbool.h>

#define BUFFER_SIZE 100

char toUpper(char c){ //convert char to uppercase to compare
    if(c>='a' && c<='z'){
        return c-32;
    }
    return c;
}
void sortArr(char *arr){  //simple bubble sort
    for(size_t i=0;i<strlen(arr);i++){
        for(size_t j=i+1;j<strlen(arr);j++){
            if(arr[i]>arr[j]){
                char tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}

void addMatchChar(char *Matches, char c){ //add to mathches if not already in(matches as pointer)
    bool isInMatches = false;
    for(size_t i=0;i<strlen(Matches);i++){ //check if already in Matches
        if(Matches[i]==toUpper(c)){
            isInMatches=true;
            break;
        }
    }
    if(!isInMatches) Matches[strlen(Matches)] = toUpper(c);
}


int main(int argc, char *argv[]){

    size_t i=0;
    char c;

    char Word[BUFFER_SIZE]="";
    char firstMatch[BUFFER_SIZE] = "";
    char Matches[BUFFER_SIZE] ="";

    bool matchFound = true;
    bool isFirstMatch = false;
    bool fullMatch = false;
    bool singleMatch = true;
    
    if(argc == 1){
        argv[1] = "";
    }else if(argc == 2){
        for(size_t i=0;i<strlen(argv[1]);i++)
            argv[1][i] =toUpper(argv[1][i]);
    }else{
        return 1;
    }
    
    while ((c = getchar()) != EOF){
        c = toUpper(c);
        if(c=='\n'){
            if(isFirstMatch){
                strcpy(firstMatch, Word);
                isFirstMatch=false;
            }
            if(matchFound && strlen(Word)==strlen(argv[1])){ //if match and end of line > mark city as found and continue
                fullMatch=true;
                strcpy(firstMatch, Word);
                Word[0] = '\0';
                i=0;
                singleMatch=false;
                continue;
            }else if(!matchFound){//reset for next word
                Word[0]='\0';
                i=0;
                matchFound=true;
                continue;
            }
            continue;
        }else if(i<strlen(argv[1]) && matchFound){
            if(c!=argv[1][i])
                matchFound=false;
        }else if(i==strlen(argv[1])&&matchFound){//write rest of word
            if(singleMatch){
                if(strlen(firstMatch)>0){
                    singleMatch=false;
                }
                isFirstMatch=true;
            }
            addMatchChar(Matches, c);
        }
    
        if(c!=argv[1][i]){
            matchFound=false;
        }
        Word[i]=c;
        i++;
        Word[i]='\0';
        
        
    }

    if (fullMatch){
        for (size_t i = 0; i < strlen(argv[1]); i++)
            argv[1][i] = toUpper(argv[1][i]); // capitalize argument
        fprintf(stdout, "Found: %s\n", firstMatch);
        
    }
    if (strlen(Matches) > 0){
        if(singleMatch){
            fprintf(stdout, "Found: %s\n", firstMatch);
        }else{
            sortArr(Matches);
            fprintf(stdout, "Enable: %s\n", Matches);
        }
    }else if(!fullMatch){
        fprintf(stdout, "Not found\n");
    }
}