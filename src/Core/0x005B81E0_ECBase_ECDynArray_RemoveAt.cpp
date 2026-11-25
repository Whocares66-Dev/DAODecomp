#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <utility>

// SoundManager::SyncProjects 0x005BB040 on tableProjects (SoundManager.h)
// FUNCTION: 0x005B81E0
template<> void ECBase::ECDynArray<std::pair<ECBase::ECString, ECBase::ECString> >::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
        this->erase(this->begin() + index, this->begin() + index + 1);
}
