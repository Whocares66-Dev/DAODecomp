#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// GameModeMovie::Update 0x006DC200 (movieQueue), AnimBase::SetBlendTreePriority 0x00A60810 (treeNames)
// FUNCTION: 0x00616D90
template<> void ECBase::ECDynArray<ECBase::ECString>::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
        this->erase(this->begin() + index, this->begin() + index + 1);
}
