#ifndef LinearAllocator_H
#define LinearAllocator_H 

#include "Allocator.h"

class LinearAllocator : public Allocator{
    protected:
    
        void* m_begin = nullptr;  //beginning of memory block
        std::size_t m_offset;  //track memory usage 
        std::size_t m_used;
    
    public:
    
        LinearAllocator(const std::size_t totalSize);
    
        virtual ~LinearAllocator(); //free m_start _ptr block

        virtual void* Allocate(const std::size_t size, const std::size_t alignment=0) override; //move linear, no reuse of freed memory

        virtual void Free(void* ptr) override;

        virtual void Init() override; 

        virtual void Reset();

    private:
        LinearAllocator(LinearAllocator &linearAllocator); 

};


#endif
