#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <cstddef>

class Allocator{
    protected:
        std::size_t m_totalSize;
        std::size_t m_allocated;
        std::size_t m_peak;
    public:
        Allocator(const std::size_t totalSize) : m_totalSize { totalSize }, m_allocated { 0 }, m_peak { 0 } {}
        virtual ~Allocator() = default;

        [[nodiscard]] virtual void* Allocate(const std::size_t size, const std::size_t allignment = 0) = 0;
        [[nodiscard]] std::size_t GetPeak() const noexcept { return m_peak; }

        virtual void Free(void* ptr) = 0;

        virtual void Init() = 0;
};

#endif