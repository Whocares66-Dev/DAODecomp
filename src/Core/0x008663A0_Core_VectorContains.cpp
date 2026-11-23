#include "ECBase/ECDynArray.h"

// FUNCTION: 0x008663A0
template<> bool ECBase::ECDynArray<unsigned int>::Contains(const unsigned int& value)
{
    return std::find(this->begin(), this->end(), value) != this->end();
}
