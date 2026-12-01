#include <stdio.h>
#include <stdlib.h>

const int  INT_MAX = 1998;

int* readfile(FILE* fptr){
int *ptr = malloc(sizeof(int) *1997);
    if (ptr == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
    int i=0;


    while (i <= 1996){
    fscanf(fptr,"%d",&ptr[i]);
    i++;
    }
    return ptr;
}
int* countIDS(int* IDS){
    int* IDScount = calloc(1000, sizeof(int));//maxid+1

    if (IDScount == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
    for (int i=0;i<1997;i++){
        int currentID = IDS[i];
        int currentVALUE = IDScount[currentID];
        int newVALUE =currentVALUE+1;
        IDScount[currentID]=newVALUE;
    }
return  IDScount;

}



int topIDMULT(int* IDScount){
    int highestValue=0;
    int second_highestValue=0;
    int third_highestValue=0;
    int highestID =0;
    int second_highestID=0;
    int third_highestID=0;
for (int i=0;i<1000;i++){
    int newVALUE = IDScount[i];
if (newVALUE>highestValue){
    third_highestValue=second_highestValue;
    second_highestValue=highestValue;
    highestValue = newVALUE;
    third_highestID =second_highestID;
    second_highestID =highestID;
    highestID =i;
}else if (newVALUE>second_highestValue){
    third_highestValue=second_highestValue;
    second_highestValue=newVALUE;
    third_highestID =second_highestID;
    second_highestID =i;
}else if (newVALUE>third_highestValue){
    third_highestValue=newVALUE;
    third_highestID=i;
}



}

    int mult = highestID*second_highestID*third_highestID;
    return mult;




}
int bottomIDmult(int* IDScount){
    int lowestValue = INT_MAX;
    int second_lowestValue = INT_MAX;
    int third_lowestValue = INT_MAX;
    int lowestID = 0;
    int second_lowestID = 0;
    int third_lowestID = 0;

    for (int i=0;i<1000;i++){
        int newVALUE = IDScount[i];




        if (newVALUE < lowestValue && newVALUE != 0){
            third_lowestValue = second_lowestValue;
            second_lowestValue = lowestValue;
            lowestValue = newVALUE;
            third_lowestID = second_lowestID;
            second_lowestID = lowestID;
            lowestID = i;
        }else if (newVALUE < second_lowestValue && newVALUE != 0){
            third_lowestValue = second_lowestValue;
            second_lowestValue = newVALUE;
            third_lowestID = second_lowestID;
            second_lowestID = i;
        }else if (newVALUE < third_lowestValue && newVALUE != 0){
            third_lowestValue = newVALUE;
            third_lowestID = i;
        }
}
    int multiplacation = lowestID*second_lowestID*third_lowestID;
    return  multiplacation;
}





int main() {

    // File pointer to store the
    // value returned by fopen
    FILE* fptr;

    // Opening the file in read mode
    fptr = fopen("1.txt", "r");

    // checking if the file is
    // opened successfully
    if (fptr == NULL) {
        printf("The file is not opened.\n");
    }else {
    int* IDS =    readfile(fptr);
    if (IDS==NULL){
        fclose(fptr);
        return -1;
    }else{
  /*  for (int i = 0; i < 1997; i++){
        printf("%d: %d\n", i, IDS[i]);
        }*/
    int*countedIDS = countIDS(IDS);
    if (countedIDS==NULL){
        free(IDS);
        fclose(fptr);
        return -1;
    }


    // for (int i = 0; i < 1000; i++){
    //       printf("%d: %d\n", i, countedIDS[i]);
    // }

    int mult = topIDMULT(countedIDS);
    int mult2 = bottomIDmult(countedIDS);
    printf("multiplication top= %d\n",mult);
    printf("multiplication bottom= %d\n",mult2);

    free(countedIDS);
    free(IDS);
    fclose(fptr);
    }
    }


    return 0;
}
