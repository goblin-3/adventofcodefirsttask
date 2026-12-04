#include <stdio.h>
#include <stdlib.h>
#define UNKNOWN  -1
#define LINEEND  -2
#define BADCHAR  -15

//const int MAX_INPUT=20022;

char* readfile(FILE* fptr,int* sizeptr){
long filesize ;

    if (!fseek(fptr,0  ,SEEK_END)){
        filesize =ftell(fptr);
        if (filesize==-1){return NULL;}
        rewind(fptr);
    }else {
        return NULL;
    }

char *ptr = malloc(sizeof(char) * filesize);
    if (ptr == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
    int i=0;


    while (i < filesize){
    int result =fscanf(fptr,"%c",&ptr[i]);

    if (result == -1){
        *sizeptr = i;


        break;
    }
    if (result == 0){
        free(ptr);
        *sizeptr = 0;
        return NULL;
    }
    i++;
    }
    *sizeptr = i;
    return ptr;
}

int* formatfile(char* unformattedData,int* sizeptr,int* rownr){

    int *ptr = malloc(sizeof(int) * *sizeptr);
    int newsize = 0;
    if (ptr == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
        for (int i = 0; i < *sizeptr; i++){
            switch (unformattedData[i]) {
                case 'r':
                    ptr[newsize] = 0;
                    break;
                case 'o':
                    ptr[newsize] = 1;
                    break;
                case 'y':
                    ptr[newsize] = 2;
                    break;
                case 'g':
                    ptr[newsize] = 3;
                    break;
                case 'b':
                    ptr[newsize] = 4;
                    break;
                case 'v':
                    ptr[newsize] = 5;
                    break;
                case '?':
                    ptr[newsize] = UNKNOWN;
                    break;
                case '\n':
                    //ptr[i] = LINEEND;//reinclude this for part 1
                    (*rownr)++;
                    newsize--;//takeout for part 1
                    break;//for part one re include the lineends and takeout newsize--
                default:
                    ptr[newsize] = BADCHAR;
                    break;
        }newsize++;


            }
        ptr[newsize] = LINEEND;//remove these 3 linse for part 1
        newsize++;
        *sizeptr = newsize;
    return ptr;

}


int helper(int* line, int len, int p) {
    for (int i = 0; i < len; i++) {
            if (line[i] == UNKNOWN) continue;
            for (int j = i + p; j < len; j += p) {
                if (line[j]!=UNKNOWN&&line[j]!=line[i]){return 0;;}
            }
        }
    return 1;
}


int patternFinder(int* size,int* Data){
int start =0;
int p =1;
int len=0;
int result =0;
for (int i=0;i<*size;i++){
    if (Data[i]==LINEEND){
        len=i-start;
        while (!helper(Data+start ,  len,  p)){
            p++;
        }
        result+=p;
        p=1;
        start=i+1;
    }

    }
return result;
}









int main(){

    FILE* fptr;
    int size =0;
    int rownr=0;
    //int rowsize=0;


    fptr = fopen("4.txt", "r");

    // checking if the file is
    // opened successfully
    if (fptr == NULL) {
        printf("The file is not opened.\n");
    }else {
    char* CHARS =    readfile(fptr,&size);
       fclose(fptr);
    if (CHARS==NULL){
        return -1;
    }else{
        int* result = formatfile(CHARS,&size,&rownr);
        free(CHARS);
        if (result==NULL){
            return -1;
        }
        // for (int i = 0; i < size; i++){
        //       printf("%d: %d\n", i, result[i]);
        // }
        int result0 = patternFinder(&size,result);
        printf("instructions: %d\n",result0);
        free(result);



    }




}
return 0;
}
