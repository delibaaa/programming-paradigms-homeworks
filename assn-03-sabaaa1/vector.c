#include "vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void VectorNew(vector *v, int elemSize, VectorFreeFunction freeFn, int initialAllocation){
    assert(elemSize>0);
    v->elemSize = elemSize;
    v->fr = freeFn;
    if(initialAllocation <= 0 ) initialAllocation = 4;
    v->allocLen = initialAllocation;
    v->elems = malloc(initialAllocation * elemSize);
    assert(v->elems!=NULL);
    v->logLen = 0;
}

void VectorDispose(vector *v) {
    assert(v != NULL);
    if (v->elems != NULL) {
        if (v->fr != NULL) {
            for (int i = 0; i < v->logLen; i++) {
                v->fr((char *)v->elems + i * v->elemSize);  
            }
        }
        free(v->elems);
        v->elems = NULL;
    }
}

int VectorLength(const vector *v) {
    return v->logLen;
}

void *VectorNth(const vector *v, int position){ 
    assert( v != NULL && position >= 0 && position < v->logLen);
    return (char *)v->elems + position * v->elemSize; 
}

void VectorReplace(vector *v, const void *elemAddr, int position){
    assert( v != NULL && position >= 0 && position < v->logLen);
    void *prevElemPtr = (char*)v->elems + position * v->elemSize;
    if(v->fr != NULL) v->fr(prevElemPtr);
    memcpy(prevElemPtr, elemAddr, v->elemSize);
}

void VectorInsert(vector *v, const void *elemAddr, int position){
    assert( v != NULL && position >= 0 && position <= v->logLen);
    if(v->allocLen == v->logLen){
        v->allocLen *=2;
        v->elems = realloc(v->elems, v->allocLen * v->elemSize);
        assert(v->elems!=NULL);
    }
    for(int i = v->logLen ; i > position ; i -- ){
       memcpy((char * )v->elems + i * v->elemSize, (char * )v->elems + (i - 1) * v->elemSize , v->elemSize);
    }
    memcpy((char * )v->elems + position * v->elemSize, elemAddr, v->elemSize );
    v->logLen ++;
}
void VectorAppend(vector *v, const void *elemAddr){
    assert( v != NULL);
    if(v->allocLen == v->logLen){
        v->allocLen *=2;
        v->elems = realloc(v->elems, v->allocLen * v->elemSize);
        assert(v->elems!=NULL);
    }
    memcpy((char * )v->elems + v->logLen * v->elemSize, elemAddr,v->elemSize);
    v->logLen++;
}

void VectorDelete(vector *v, int position) {
    void *elemAddr = (char*)v->elems + v->elemSize * position;
    if (v->fr != NULL) {
        v->fr(elemAddr);
    }
    if (position != v->logLen - 1) {
        void *src = (char*)elemAddr + v->elemSize;
        memmove(elemAddr, src, (v->logLen - position - 1) * v->elemSize);
    }
    v->logLen--;
}


void VectorSort(vector *v, VectorCompareFunction compare) {
    assert(v != NULL && compare != NULL);
    qsort(v->elems, v->logLen, v->elemSize, compare);
}

void VectorMap(vector *v, VectorMapFunction mapFn, void *auxData){
    assert(v!=NULL && mapFn != NULL);
    for(int i = 0 ; i < v->logLen ; i ++){
    void *ptr = (char*)v->elems + i * v->elemSize;
    mapFn(ptr,auxData);
    }
}

static const int kNotFound = -1;

int VectorSearch(const vector *v, const void *key, VectorCompareFunction searchFn, int startIndex, bool isSorted){ 
    // assert(v!=NULL && searchFn != NULL && startIndex >=0 && startIndex < v->logLen);
    void *ptr = NULL;
    if(isSorted){
        ptr = bsearch(key, (char*)v->elems + startIndex * v->elemSize, v->logLen - startIndex, v->elemSize, searchFn);  
    }
    else{
        for(int i = startIndex ; i <  v->logLen; i++){
           if(searchFn(key, (char*)v->elems + i * v->elemSize) == 0){
            ptr = (char*)v->elems + i * v->elemSize;
            return i;
           }
        }
    }
    if(ptr!=NULL) return ((char*)ptr - (char*)v->elems) / v->elemSize;
    return kNotFound;
} 
