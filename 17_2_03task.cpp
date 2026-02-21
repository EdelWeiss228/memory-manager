#include <stdio.h>
#include "os_mem.h"
#include <iostream>
using namespace std;

int memorySize = 0, 
numberofBlocks = 0, 
freedBlocksFlag =0;

typedef struct node{
    int addr;
    int size;
}node;

node* listofBlocks = NULL;

void myRealloc(int size){
    if (listofBlocks == NULL){
       listofBlocks = (node*)malloc(sizeof(node)); 
       return;
    }
    node* tmp = (node*)malloc(sizeof(node)*(size));
    for (int i = 0; i < size-1; i++){
        tmp[i].size=listofBlocks[i].size;
        tmp[i].addr=listofBlocks[i].addr;
    }
    free (listofBlocks);
    listofBlocks = tmp;
}

int myCreate(int size, int num_pages){
    if((size>0)&&(memorySize==0)){
        memorySize=size;
        return 1;
    }
    else{
        return 0;
    }
}

int myDestroy(){
    if(memorySize==0){
        return 0;
    }
    memorySize = 0;
    numberofBlocks = 0;
    freedBlocksFlag = 0;
    free(listofBlocks);
    listofBlocks=NULL;
    return 1;
}

node findMostLeftBlock(){
    node tmp=listofBlocks[0];
    for (int i = 1; i<numberofBlocks; i++) {
        if (tmp.addr>listofBlocks[i].addr) {
            tmp=listofBlocks[i];
        }
    }
    return tmp;
}

node findMostRightBlock(){
    node tmp = listofBlocks[0];
    for (int i = 1; i<numberofBlocks; i++) {
        if (tmp.addr<listofBlocks[i].addr) {
            tmp=listofBlocks[i];
        }
    }
    return  tmp;
}

int myGetMaxBlockSize() {
    int maxBlockSize=0, tmp=0;
    if(numberofBlocks){
        node tmpBlock = findMostRightBlock();
        maxBlockSize = memorySize - tmpBlock.addr - tmpBlock.size;
        if(freedBlocksFlag){
            for (int i = 1; i < numberofBlocks; i++){
                tmp=listofBlocks[i].addr-listofBlocks[i-1].size-listofBlocks[i-1].addr;
                if(tmp>maxBlockSize){
                    maxBlockSize=tmp;
                }
            }
        }
    return maxBlockSize;
    }
    else {
        return memorySize;
    }
}

int myFree(mem_handle_t h) {
    if(memorySize==0){
        return 0;
    }
    freedBlocksFlag=1;
    if ((h.addr == 0) && (h.size == listofBlocks[0].size)){
        listofBlocks[0].size = 0;
        return 1;
    }
    for (int i = 0; i < numberofBlocks; i++){
        if (h.addr==listofBlocks[i].addr){
            if(h.size==listofBlocks[i].size){
                for (i; i < numberofBlocks-1; i++){
                    listofBlocks[i].addr=listofBlocks[i+1].addr;
                    listofBlocks[i].size=listofBlocks[i+1].size;
                }
                myRealloc(numberofBlocks);
                numberofBlocks--;
                return 1;
            }
        }
    }
    return 0;
}

int isFree(int address){
    for (int i = 1; i<numberofBlocks; i++) {
        if(listofBlocks[i].addr<=address<=(listofBlocks[i].addr+listofBlocks[i].size)){
            return 0;
        }
    }
    return 1;
}

int findAvaibleMemory(int block_size){
    if (numberofBlocks < 1) return -1;
    node rightBlock = findMostRightBlock();
    int avaibleMemoryAddress = rightBlock.addr+rightBlock.size, tmp = 0;
    for (int i =0; i<numberofBlocks; i++) {
        if(listofBlocks[i].addr==0){
            if (listofBlocks[i].size!=0) {
                break;
            }
            else{
                node leftBlock = listofBlocks[numberofBlocks-1];
                //cout<<numberofBlocks<<"  "<<leftBlock.addr<<"  "<<leftBlock.size<<endl;
                for (int j = 0; j<numberofBlocks; j++) {
                    if((leftBlock.addr!=0)&&(leftBlock.addr > listofBlocks[j].addr)&&(j!=i)){
                        leftBlock = listofBlocks[j];
                    }
                }
                if (leftBlock.addr<block_size) {
                    goto n;
                }
                else{
                    avaibleMemoryAddress=0;
                    return avaibleMemoryAddress;
                }
            }
        }
        
        else{
n:
            node tmpBlock=findMostLeftBlock();
            if (tmpBlock.addr>block_size) {
                return 0;
            }
            else{
                break;
            }
        }
    }
    
    for (int i = 0; i < numberofBlocks-1; i++){
        for (int j = 1; j < numberofBlocks; j++){
            tmp = listofBlocks[j].size-listofBlocks[i].addr-listofBlocks[i].size;
            if (tmp == 0){
                goto p;
            }
            int addressisFree = isFree(tmp);
            if ((tmp<avaibleMemoryAddress)&&(tmp>block_size)&&(addressisFree)) {
                avaibleMemoryAddress = tmp;
            }
        }
 p:
        tmp = 0;
    }
    if (block_size>avaibleMemoryAddress){
        avaibleMemoryAddress = listofBlocks[numberofBlocks-1].addr+listofBlocks[numberofBlocks-1].size;
    }
    return avaibleMemoryAddress;
}

mem_handle_t myAlloc(int block_size) {
    if (block_size>memorySize||block_size<=0||memorySize==0||(block_size>myGetMaxBlockSize())){
        return {0,0};
    }
    if (freedBlocksFlag) {
        int bf_address = findAvaibleMemory(block_size);
        if (bf_address<0) {
            return {0,0};
        }
        myRealloc(numberofBlocks+1);
        listofBlocks[numberofBlocks].addr = bf_address;
        listofBlocks[numberofBlocks].size = block_size;
    }
    else{
        if(numberofBlocks!=0){
            myRealloc(numberofBlocks+1);
            listofBlocks[numberofBlocks].addr=listofBlocks[numberofBlocks-1].size+listofBlocks[numberofBlocks-1].addr;
        }
        else{
            myRealloc(numberofBlocks+1);
            listofBlocks[numberofBlocks].addr=0;
        }
        listofBlocks[numberofBlocks].size=block_size;
    }
    numberofBlocks++;
    return {listofBlocks[numberofBlocks-1].addr, listofBlocks[numberofBlocks-1].size};
}

int myGetFreeSpace() {
    if(memorySize==0){
        return 0;
    }
    int freeSpase = 0;
    freeSpase = memorySize - listofBlocks[numberofBlocks-1].size-listofBlocks[numberofBlocks-1].addr;
    for (int i = 1; i < numberofBlocks; i++){
        freeSpase += (listofBlocks[i].addr-listofBlocks[i-1].size-listofBlocks[i-1].addr);
    } 
    return freeSpase;  
}

void myPrintBlocks() {
   for (int i = 0; i < numberofBlocks; i++){
        if (listofBlocks[i].addr == 0 && listofBlocks[i].size == 0) {
            continue;
        }
        printf("%d %d\n", listofBlocks[i].addr, listofBlocks[i].size);
   }
}

mem_handle_t myGetBlock(int addr, int size) {
    for (int i = 0; i < numberofBlocks; i++){
        if ((listofBlocks[i].addr<=addr)&&(listofBlocks[i].addr+listofBlocks[i].size)>=(addr+size)){
            return {listofBlocks[i].addr, listofBlocks[i].size};
        }
    }
    return {0, 0};
}

void setup_memory_manager(memory_manager_t* mm) {
    mm->create = myCreate; 
    mm->destroy = myDestroy; 
    mm->alloc = myAlloc; 
    mm->get_max_block_size = myGetMaxBlockSize; 
    mm->get_free_space = myGetFreeSpace; 
    mm->print_blocks = myPrintBlocks; 
    mm->free = myFree; 
}

