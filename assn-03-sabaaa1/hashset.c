#include "hashset.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

void HashSetNew(hashset *h, int elemSize, int numBuckets,
		HashSetHashFunction hashfn, HashSetCompareFunction comparefn, HashSetFreeFunction freefn)
{
	assert(hashfn!=NULL);
	assert(comparefn != NULL);
	h->elemSize = elemSize;
	h->numBuckets = numBuckets;
	h->buckets = malloc(numBuckets * sizeof(vector*));
	assert(h->buckets!=NULL);
	h->numElems = 0;
	h->cmpF = comparefn;
	h->hashF = hashfn;
	h->freeF = freefn;

	for (int i = 0; i < h->numBuckets; i++) {
		*(h->buckets + i) = malloc(sizeof(vector)); 
		assert(*(h->buckets + i) != NULL);
		VectorNew(*(h->buckets + i), h->elemSize, h->freeF, 0);  
	}
}

void HashSetDispose(hashset *h){
	for(int i = 0 ; i < h->numElems; i ++){
		VectorDispose(h->buckets[i]);
	}
	free(h->buckets);
}

int HashSetCount(const hashset *h)
{ 
	return h->numElems;
}

void HashSetMap(hashset *h, HashSetMapFunction mapfn, void *auxData)
{
  assert(mapfn != NULL);
  for (int i = 0; i < h->numBuckets; i++){
	vector *v = h->buckets[i];
    VectorMap(v, mapfn, auxData);
  }
}

void HashSetEnter(hashset *h, const void *elemAddr)
{
	assert(elemAddr != NULL);
	int bucket = h->hashF(elemAddr, h->numBuckets);
	assert(bucket >= 0 && bucket <= h->numBuckets - 1);
	int position = VectorSearch(h->buckets[bucket], elemAddr, h->cmpF, 0, false);
	if (position == -1) {
		VectorAppend(h->buckets[bucket], elemAddr);
		VectorSort(h->buckets[bucket], h->cmpF);
		h->numElems++;
		return;
	}
	VectorReplace(h->buckets[bucket], elemAddr, position);
}

void *HashSetLookup(const hashset *h, const void *elemAddr)
{ 
	assert(elemAddr != NULL);
  	int hashCode = h->hashF(elemAddr, h->numBuckets);
  	assert(hashCode >= 0 && hashCode <= h->numBuckets-1);
  	int position = VectorSearch(h->buckets[hashCode], elemAddr, h->cmpF, 0, false);
  	if (position == -1) return NULL;
	return VectorNth(h->buckets[hashCode], position);
}