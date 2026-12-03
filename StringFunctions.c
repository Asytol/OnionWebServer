#include <stdio.h>
#include <string.h>

int ReplaceCharacter(char* string, int length, char Replaced, char Replacement){
    for (int i = 0; i < length; i++){
        if (string[i] == Replaced){
            string[i] = Replacement;
        }        
    }
    
    return 0;
}

int ReplaceCharacters(char* string, int length, char* Replaced,int RdLength , char Replacement){
    for (int i = 0; i < length; i++){

        if (strncmp(string + i,Replaced ,RdLength) == 0){
            string[i] = Replacement;
            
            for(int j = (i + 1); j < (length - RdLength + 1); j++){
                string[j] = string[j + (RdLength - 1)];
            }
            length -= RdLength - 1;
        }
    }

    return length;
}