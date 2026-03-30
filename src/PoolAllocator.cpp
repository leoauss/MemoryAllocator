#include "PoolAllocator.h"
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <algorithm>    

#ifdef _DEBUG
#include <iostream>
#endif

PoolAllocator::PoolAllocator(const std::size_t totalSize, const std::size_t chunkSize): Allocator(totalSize){
    assert(chunkSize >= 8 && "Chunk size must be greater or equal to 8");
    assert(totalSize % chunkSize == 0 && "Total Size must be a multiple of Chunk Size");
    this->m_chunkSize = chunkSize;
}

void PoolAllocator::Init(){
    m_start = malloc(m_totalSize); //Alocate total size 
    assert(m_start != nullptr && "Failed to allocate memory block"); // Malloc failure
    Clear(); //Resets all internal structure for allocator to start again
}

PoolAllocator::~PoolAllocator(){
    free(m_start);
}

void* PoolAllocator::Allocate(const std::size_t aSize, const std::size_t alignment){
    Node* slot = m_freeList.pop();
    if(slot != nullptr){
        m_allocated += m_chunkSize;

        #ifdef _DEBUG
            m_peak = std::max(m_peak, m_allocated); // Calculate the peak memory usage for analysis purposes
        #endif
    }

    return (void*)slot;
}

void PoolAllocator::Free(void* ptr){
    if(ptr == nullptr) return; // edge case : if the pointer is null
    m_allocated -= m_chunkSize; // Decrease the allocated size by chunk size
    m_freeList.push((Node*) ptr); // Push the pointer to the free list to be reused again
}

void PoolAllocator::Clear(){
    m_allocated = 0;
    m_peak = 0;

    const int NumberOfChunks = m_totalSize / m_chunkSize;
    for(int i = 0; i < NumberOfChunks; i++){
        std::size_t target = (std::size_t)m_start + i * m_chunkSize; //calculate the address of each chunk
        m_freeList.push((Node*) target);
    }
}