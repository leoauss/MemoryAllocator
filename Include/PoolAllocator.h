#include "Allocator.h"
#include "StackLinkedList.h"

class PoolAllocator : public Allocator {
    private:
        struct poolNode{ };
        using Node = StackLinkedList<poolNode>::Node; // typealias for poolNode to access node of that type
        StackLinkedList<poolNode> m_freeList; // Linked List to keep track of free nodes
        void* m_start = nullptr; // head address of the pool
        std::size_t m_chunkSize; // size of each chunk in the pool
    public:
        PoolAllocator(const std::size_t totalSize, const std::size_t chunkSize); // Construcotor to initialize the pool allocator with total size and chunk size    

        virtual ~PoolAllocator() = default;
        
        virtual void* Allocate(const std::size_t size, const std::size_t alignment = 0) override;

        virtual void Free(void* ptr) override;

        virtual void Init() override;

        virtual void Clear();
    
    private:
        PoolAllocator(PoolAllocator &poolAllocator);
};