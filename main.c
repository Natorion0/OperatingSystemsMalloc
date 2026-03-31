#include<unistd.h>
#include<stdlib.h>
#include<stdio.h>



typedef struct HEADER_TAG {
struct HEADER_TAG * ptr_next; /* points to the next free block */
size_t bloc_size; /* size of the memory block in bytes */
long magic_number; /* 0xBAAAAAAAAADA110CL */ //buffer overflow
} HEADER;
HEADER *head = NULL; //head of free list


void* malloc(int n){
        size_t sizeOfMem = sizeof(struct HEADER_TAG) + n;

        HEADER *curr = head;
        HEADER *prev = NULL;

        while(curr != NULL){
                if(curr->bloc_size == sizeOfMem){
                        if(prev ==NULL){
                                head = curr->ptr_next;

                        }else{
                                prev->ptr_next = curr->ptr_next;
                        }


                        curr->ptr_next = NULL;
                        return curr;
                }
                //logic for splitting chunk if too large during allocation
                if(curr->bloc_size >sizeOfMem){
                        size_t remSize = curr->bloc_size - sizeOfMem;

                        if(remSize >= sizeof(HEADER)){
                                HEADER *split = (HEADER*)((char*)curr+sizeOfMem);

                                split->ptr_next = curr->ptr_next;
                                split->magic_number = 0xBAAAAAAAAADA110CL;
                                split->bloc_size = remSize;
                                if(prev ==NULL){
                                        head = split;
                                }else{
                                        prev->ptr_next =split;
                                }

                        curr->ptr_next = NULL;
                        curr->bloc_size = sizeOfMem;
                        curr->magic_number = 0xBAAAAAAAAADA110CL;

                        return curr;


                        }




                }
                prev = curr;
                curr = curr->ptr_next;
        }

        HEADER *chunk =sbrk(sizeOfMem);

        chunk->ptr_next =NULL;
        chunk->bloc_size=sizeOfMem;
        chunk->magic_number =  0xBAAAAAAAAADA110CL;
        return chunk;

}


void free(void *ptr){
        HEADER *chunk =(HEADER*) ptr;
        HEADER *curr = head;
        HEADER *prev =NULL;

        while(curr != NULL && curr < chunk){
                prev = curr;
                curr = curr->ptr_next;


        }
        chunk->ptr_next = curr;
        if(prev ==NULL){
                head = chunk;
        }else{
                prev->ptr_next = chunk;
        }

        //coalesce if next is adjeacent
        if(chunk->ptr_next != NULL && (char*)chunk + chunk->bloc_size == (char*)chunk->ptr_next){
                chunk->bloc_size += chunk->ptr_next->bloc_size;
                chunk->ptr_next = chunk->ptr_next->ptr_next;
        }

        //coalesce with prev
        if(prev != NULL && (char*)prev + prev->bloc_size == (char *) chunk){
                prev->bloc_size += chunk->bloc_size;
                prev->ptr_next = chunk ->ptr_next;
        }

}

void preAlloc(int n){
        HEADER *chunk = sbrk(n);

        chunk->ptr_next = NULL;
        chunk->magic_number = 0xBAAAAAAAAADA110CL;
        chunk->bloc_size = n;
        head = chunk;
}

int main(){

        //insert by size of "bytes"
        int n;
        HEADER *chunk;
        printf("ENTER number of bytes to allocate: ");
        scanf("%d",&n);

        chunk = malloc_fame(n);

        printf("Block Size: %zu\n",chunk->bloc_size);
        printf("Magic number: %lx\n", chunk->magic_number);



        exit(0);
}
