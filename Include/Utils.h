#ifndef Utils_h
#define Utils_h
#include <cstddef>

class Utils {
    public:
        static const std::size_t CalcPadding (const std::size_t baseAddress, const std::size_t alignment){ //align multiple address 
            const std::size_t multiplier = (baseAddress/alignment)+1; //next aligned block as multiplier 
            const std::size_t alignedAddress = multiplier*alignment;
            const std::size_t padding = alignedAddress - baseAddress; //space to store address 
            return padding;
        }

       	static const std::size_t CalcPaddingWithHeader(const std::size_t baseAddress, const std::size_t alignment, const std::size_t headerSize) {
		std::size_t padding = CalcPadding(baseAddress, alignment);
		std::size_t neededSpace = headerSize; //remaining space 
       

        if(padding < neededSpace){
            neededSpace -= padding;
            if(neededSpace & alignment > 0){
                padding += alignment * (1+(neededSpace /alignment));
            }else{
                padding += alignment * (neededSpace/alignment);
            }
        }
        return padding;
    }
};

#endif