#include "LinearAllocator.h"
#include "Utils.h"  
#include <stdlib.h>    
#include <cassert> 
#include <algorithm>    
#ifdef _DEBUG
#include <iostream>
#endif

LinearAllocator::LinearAllocator(const std::size_t totalSize): Allocator(totalSize){}

void LinearAllocator::Init(){
    if (m_begin != nullptr) {
        free(m_begin);
    }
    m_begin = malloc(m_totalSize);
    m_offset = 0;
}

LinearAllocator::~LinearAllocator() {
    free(m_begin);
    m_begin = nullptr;
}

void* LinearAllocator::Allocate(const std::size_t size, const std::size_t alignment){
    std::size_t padding = 0;
    std::size_t paddedAddress = 0;
    const std::size_t currentAddress = (std::size_t) m_begin + m_offset;

    if (alignment != 0 && m_offset % alignment != 0) { //alignment needed, find next alignment and update offset
        padding = Utils::CalcPadding(currentAddress, alignment);
    }

    if (m_offset + padding + size > m_totalSize) {
        return nullptr;
    }

    m_offset += padding;
    const std::size_t nextAddress = currentAddress + padding;
    m_offset += size;

#ifdef _DEBUG
    std::cout << "A" << "\t@C " << (void*) currentAddress << "\t@R " << (void*) nextAddress << "\tO " << m_offset << "\tP " << padding << std::endl;
#endif

    m_allocated = m_offset;
    m_peak = std::max(m_peak, m_allocated);

    return (void*) nextAddress;
}

void LinearAllocator::Free(void* ptr){
    assert(false && "Use Reset() method");
}

void LinearAllocator::Reset(){
    m_offset = 0;
    m_allocated = 0;
    m_peak = 0;
}