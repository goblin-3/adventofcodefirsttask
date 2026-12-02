#include <stdio.h>
#include <stdlib.h>


const int MAX_INPUT=1067;

char* readfile(FILE* fptr,int* sizeptr){
char *ptr = malloc(sizeof(char) *MAX_INPUT);
    if (ptr == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
    int i=0;


    while (i < MAX_INPUT){
    int result =fscanf(fptr, "%c",&ptr[i]);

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

int* convertor(char* cahrlist,int* size){
int *ptr = malloc(sizeof(int) * *size);
    for (int i = 0; i < *size; i++){
        switch (cahrlist[i]) {
            case 'r':
                ptr[i] = 0;
                break;
            case 'o':
                ptr[i] = 1;
                break;
            case 'y':
                ptr[i] = 2;
                break;
            case 'g':
                ptr[i] = 3;
                break;
            case 'b':
                ptr[i] = 4;
                break;
            case 'v':
                ptr[i] = 5;
                break;
            default:
                ptr[i] = -1;
                break;
    }


        }
return ptr;

        }


int travel(int* nrlist,int* size,int currentposition){
    int distance =0;
    int total =0;
    for (int i=0; i<*size; i++) {
        distance = nrlist[i]-currentposition;
        if (distance>0){
            currentposition= nrlist[i];
            total=total+distance;
        }else{
            currentposition= nrlist[i];
            total=total+distance+6;
        }
    }
    return total;


}

void availability(int* nrlist, int* size, int* counts){

    for (int i = 0;i < *size ;i++){
        counts[nrlist[i]]++;
    }

}
int bestTravel(int* counts, int* size, int currentposition){
    int distance[6] ={0};
    int total =0;
    int currenthigh=0;
    int currenthighpos=0;
    for (int i=0; i<*size; i++) {
        currenthigh=0;
        currenthighpos=0;
        for (int j=0;j<6;j++){
        distance[j] = j-currentposition;
        if (distance[j]>0){
            if (distance[j]>currenthigh&&counts[j]>0){
                currenthigh=distance[j];
                currenthighpos =j;
            }
        }else{
            distance[j]=distance[j]+6;
            if (distance[j]>currenthigh&&counts[j]>0){
                currenthigh=distance[j];
                currenthighpos =j;
            }
        }

        }
        total = total+currenthigh;
        counts[currenthighpos]=counts[currenthighpos]-1;
        currentposition =+currenthighpos;

    }
    return total;
}



int main(){


// value returned by fopen
FILE* fptr;
int size =0;
int position=0;
int counts[6] = {0};

// Opening the file in read mode
fptr = fopen("2.txt", "r");

// checking if the file is
// opened successfully
if (fptr == NULL) {
    printf("The file is not opened.\n");
}else {
char* CHARS =    readfile(fptr,&size);
if (CHARS==NULL){
    fclose(fptr);
    return -1;
}else{

      // for (int i = 0; i < size; i++){
      //     printf("%i: %c\n", i, CHARS[i]);
      //     }
      //
int* nrlist = convertor(CHARS, &size);
int total_distance =travel( nrlist,  &size, position);
printf("%i\n", total_distance);
availability(nrlist,  &size, counts);
for (int i=0;i<6;i++){
printf("counts: %i\n", counts[i]);
}
int result=bestTravel(counts,  &size,  position);
printf("greedy distance: %i\n",result);
free(nrlist);
}
fclose(fptr);
free(CHARS);

}
 return 0;
}
