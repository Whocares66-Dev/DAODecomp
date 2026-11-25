#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x005DD830
template<> void* ECBase::ECDynArray<SmartData::Attribute<int>>::GetAt(unsigned int index)
{
    if (index < this->size()) return &this->CheckedAt(index);
    return &s_default;
}
