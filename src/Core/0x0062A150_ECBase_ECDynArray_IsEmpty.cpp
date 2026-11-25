#include "ECBase/ECDynArray.h"
#include <utility>

// FUNCTION: 0x0062A150
template<> bool ECBase::ECDynArray<std::pair<unsigned int, unsigned int> >::IsEmpty()
{
    return this->empty();
}
