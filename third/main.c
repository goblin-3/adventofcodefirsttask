#include <stdio.h>
#include <stdlib.h>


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

int* formatfile(char* unformattedData,int* sizeptr,int* columnsize,int* rowsize){
    int notalreadyflagged=1;


    for (int i=0;i<*sizeptr;i++){

        if (unformattedData[i]=='\n'&&notalreadyflagged){
            notalreadyflagged=0;
            *columnsize = i;
        }
        if (unformattedData[i]=='\n'){
            *rowsize += 1;
        }


    }

    int *Data = malloc((sizeof(int) * *columnsize * *rowsize));
    if (Data == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
    int j = 0;
    for (int i=0;i<*sizeptr;i++){

        if (unformattedData[i]!='\n'){
            switch (unformattedData[i]) {
                case '.':
                    Data[j] = 0;
                    break;
                case '#':
                    Data[j] = 1;
                    break;

            }

            j++;
        }


    }
    *sizeptr =j;
    return Data;

}

int countsquares(int* forest,int* rows,int* colums){
    int squares=0;for (int r = 0; r < *rows; r++){
            for (int c = 0; c < *colums; c++){
                if (forest[r * *colums + c] == 1){
                    for (int j = 1; r+(j)<*rows&&c+(j)<*colums; j++){
                        if (forest[r* *colums+(c+j)] && forest[(j+r)* *colums+(c)] && forest[(j+r)* *colums+(c+j)]){
                            squares++;
                        }
                    }
                }
            }
        }
        return squares;


}


int helper(int *forest, int rows, int cols, int r, int c){
//int result =0;
    if ( r>=0 && r<rows &&c>=0 &&c<cols){
        return forest[r * cols + c] == 1;
    } else {
        return 0;
    }

}

int thecoolercountsquares(int* forest,int* rows,int* colums){
    int squares=0;
    for (int r = 0; r < *rows; r++){            // every row
        for (int c = 0; c < *colums; c++){        // every column
            if (helper(forest, *rows, *colums, r, c)){   // is it a tree?
                for (int a = 1; a < *colums; a++){      //nested loops now check if square using vectors
                    for (int b = 0; b < *rows; b++){
                        if (helper(forest, *rows, *colums, r + b, c + a) && helper(forest, *rows, *colums, r + b+ a, c + a-b) && helper(forest, *rows, *colums, r + a, c - b)){
                            squares++;
                        }
                    }
                }




            }
        }
    }
        return squares;


}




int main(){

    FILE* fptr;
    int size =0;
    int columnsize=0;
    int rowsize=0;


    fptr = fopen("3.txt", "r");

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
        int* result = formatfile(CHARS,&size,&columnsize,&rowsize);
        free(CHARS);
        if (result==NULL){
            return -1;
        }
        printf("columnsize: %i\nrowsize: %i\n",columnsize,rowsize);

        // for (int i =0;i<size;i++){
        //     printf("%i",result[i]);
        // }printf("\n");
        //
        int squares =countsquares(result, &rowsize, &columnsize);
        printf("squares:%i\n",squares);
        int squares2 = thecoolercountsquares(result, &rowsize, &columnsize);
        printf("squares2:%i\n", squares2);



           free(result);

    }




}
return 0;
}
