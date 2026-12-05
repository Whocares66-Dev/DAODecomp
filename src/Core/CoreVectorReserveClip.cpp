#include "PCH/CorePCH.h"
#include <vector>
#include "Core/Vector.h"
#include "EC/Cutscene/Actor/ClipRecord.h"

// FUNCTION: 0x007D67E0 Core::Vector::VectorReserveIfLarger<EC::Cutscene::Actor::ClipRecord>
template <class T> void Core::Vector::VectorReserveIfLarger(unsigned int size)
{
    std::vector<T> &items = *reinterpret_cast<std::vector<T> *>(this);
    if (size > items.size())
    {
        items.reserve(size);
    }
}
template void Core::Vector::VectorReserveIfLarger<EC::Cutscene::Actor::ClipRecord>(unsigned int);
