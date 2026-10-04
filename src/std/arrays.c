#include "arrays.h"

int minInIntArray(int* array, int size){
    int num = array[0];
    for (int i=1; i<size; i++){
        if (array[i] < num){
            num = array[i];
        }
    }
    return num;
}

int maxInIntArray(int* array, int size){
    int num = array[0];
    for (int i=1; i<size; i++){
        if (array[i] > num){
            num = array[i];
        }
    }
    return num;
}

bool existInIntArray(int* array, int size, int num){
    for(int i=0; i<size; i++){
        if (array[i] == num){
            return true;
        }
    }
    return false;
}

void orderByAsc(int* array, int size){
    for(int i=0; i<size-1; i++){
        for(int j=i+1; j<size; j++){
            if(array[i] > array[j]){
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
    printf("\nOrden Ascendente:");
    printIntArray(array, size);
}

void orderByDesc(int* array, int size){
    for(int i=0; i<size-1; i++){
        for(int j=i+1; j<size; j++){
            if(array[i] < array[j]){
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
    printf("\nOrden Descendente:");
    printIntArray(array, size);
}

void printIntArray(int* array, int size){
    printf("\n\n");
    for (int i=0; i<size; i++){

        if ((i != 0) && ((i % 10) == 0)){
            printf("\n");
        }

        if ((array[i] > -1) && (array[i] < 10)){
            printf ("[   %d ]", array[i]);
        } else if ((array[i] > 9) && (array[i] < 100)){
            printf ("[  %d ]", array[i]);
        } else {
            printf ("[ %d ]", array[i]);
        }
    }
}

