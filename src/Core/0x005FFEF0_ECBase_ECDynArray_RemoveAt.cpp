#include "CCModule.h"

// CCModule::RemoveNamedSlot 0x00600270 on tagIndex (+0x198)
// FUNCTION: 0x005FFEF0
template<> void ECBase::ECDynArray<TagIndexEntry>::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
        this->erase(this->begin() + index, this->begin() + index + 1);
}
