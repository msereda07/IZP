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
    
    char str1[BUFFER_SIZE];
    char Matches[BUFFER_SIZE] ="";
    char firstMatch[BUFFER_SIZE] = "";
    
    bool newWord = true;
    bool matchFound = true;
    bool fullMatch = false;
    bool singleMatch = true;

    scanf("%100[^\n]\n", str1);

    if(argc == 1){
        argv[1] = "";
    }else if(argc == 2){
        
    }else{
        
        return 1;
    }
    for(size_t i=0;i<strlen(str1);i++){
        if(newWord){
            matchFound=true;
            newWord=false;
            
            for (size_t j = 0; j < strlen(argv[1]); j++) { //check for match to argv[1]
                if (toUpper(str1[i+j]) != toUpper(argv[1][j])) {
                    matchFound = false;
                    break;
                }
            }
            if(matchFound && str1[i+strlen(argv[1])]==92 && str1[i+strlen(argv[1])+1]=='n'){ //if match and end of line > mark city as found and continue
                fullMatch=true; 

                for(size_t j=0;str1[i+j]!=92 && str1[i+j+1]!='n';j++){
                    firstMatch[j]=toUpper(str1[i+j]);
                }

                singleMatch=false;

            }else if(matchFound){ 
                if(singleMatch){

                    if(strlen(firstMatch)>0){
                        singleMatch=false;
                    }

                    for(size_t j=0;j<strlen(argv[1]);j++){ //write first partial match
                        firstMatch[j]=toUpper(argv[1][j]);
                    }
                    for(size_t j=0;str1[i+strlen(argv[1])+j]!=92 && str1[i+strlen(argv[1])+j+1]!='n';j++){
                        firstMatch[strlen(argv[1])+j]=toUpper(str1[i+strlen(argv[1])+j]);
                    }
                }
                addMatchChar(Matches, str1[i+strlen(argv[1])]);  
            }

        }else if(str1[i]== 92 && str1[i+1]=='n'){ //handle end of line
            i++;
            newWord=true;
        }else if(str1[i]== EOF) //handle end of file
            break;

    }
                                    //logic for output
    if (fullMatch){
        for (size_t i = 0; i < strlen(argv[1]); i++)
            argv[1][i] = toUpper(argv[1][i]); // capitalize argument
        fprintf(stdout, "Found: %s%cn", firstMatch, 92);
        
    }
    if (strlen(Matches) > 0){
        if(singleMatch){
            fprintf(stdout, "Found: %s%cn", firstMatch, 92);
        }else{
            sortArr(Matches);
            fprintf(stdout, "Enable: %s%cn", Matches, 92);
        }
    }else if(!fullMatch){
        fprintf(stdout, "Not found%cn", 92);
    }
}