
#ifndef MEMORY_ALLOCATORS_IO_H_INCLUDED
#define MEMORY_ALLOCATORS_IO_H_INCLUDED

#include <iostream>

namespace IO
{
    template <typename T, typename CharT = std::char_traits<T>>
    std::basic_ostream<T, CharT>&
        endl(std::basic_ostream<T, CharT>& outputStream)
    {
        return outputStream << outputStream.widen('\n');
    }
}

#endif // MEMORY_ALLOCATORS_IO_H_INCLUDED