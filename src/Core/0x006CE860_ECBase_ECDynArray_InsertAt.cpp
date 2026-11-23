#include "ECBase/ECDynArray.h"

// FUNCTION: 0x006CE860
template<>
void ECBase::ECDynArray<void*>::InsertAt(void* const& value, unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}
