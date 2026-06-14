#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    size_t capacity; 
    size_t length;
    int *data;
}IntVector;

void IntVectorInit(IntVector *vector,  int capacity){
    vector->capacity = capacity;
    vector->length = 0;
    vector->data = malloc(capacity * sizeof(int));

    if(vector->data == NULL){
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
}

void IntVectorDestroy(IntVector *vector){
    /*Aplicar primeiro no vector->data, se aplicar no vector, eu perco a referência para data
      Isso causará um memory leak
    */
    free(vector->data); 
    vector->data = NULL;
    vector->length=0;
    vector->capacity=0;
}

bool isVectorFull(IntVector *vector){
    if(vector->length == vector->capacity) return true;
    return false;
} 

bool isVectorEmpty(IntVector *vector){
    if(vector->length == 0) return true;
    return false;
} 

void add(IntVector *vector, int position, int value){
    if(position >= vector->capacity){
        fprintf(stderr, "vector index out of range!\n");
        return;
    }
    vector->data[position] = value;
    vector->length++;
}

void push_back(IntVector *vector, int value){
    if(isVectorFull(vector)){
        fprintf(stderr, "Vector is full!\n");
        return;
    } 

    int last = vector->length;
    add(vector, last, value);
}


void push_front(IntVector *vector, int value){
    if(isVectorEmpty(vector)){
        add(vector, 0, value);
        return;
    }

    if(isVectorFull(vector)){
        fprintf(stderr, "Vector is full!\n");
        return;
    }

    for(int i = vector->length; i>0; i--){
        vector->data[i] = vector->data[i-1];
    }

    vector->data[0] = value;
    vector->length++;  
}

void pop(IntVector *vector){
    if(isVectorEmpty(vector)) return;
    vector->length--;
}

void shift(IntVector *vector){
     if(isVectorEmpty(vector)) return;
     for(int i = 0; i<vector->length-1; i++){
        vector->data[i] = vector->data[i+1];
    }  
    vector->length --;
}

//remove from any position
void rmv(IntVector *vector, int index){
    if(isVectorEmpty(vector)) return;
    if(index > vector->length) {
        fprintf(stderr, "vector index out of range!\n");
        return;
    }

    for(int i = index; i<vector->length-1; i++){
        vector->data[i] = vector->data[i+1];
    }  

    vector->length --;
}


void toString(IntVector *vector){
     printf("[ ");
    for(int i=0; i<vector->length; i++){
        printf("%d ", vector->data[i]);
    }
     printf("]\n");
}

int main(){
    IntVector vector;
    IntVectorInit(&vector, 4);

    push_back(&vector, 3);
    push_back(&vector, 4);
    push_back(&vector, 5);
    toString(&vector);

    push_front(&vector, 2);
    toString(&vector);

    pop(&vector);
    toString(&vector);

    shift(&vector);
    toString(&vector);

    push_front(&vector, 2);
    push_front(&vector, 1);
    toString(&vector);

    rmv(&vector, 1);
    toString(&vector);

    IntVectorDestroy(&vector);
}