#include <algorithm>
#include <utility>
#include <vector>
#include "Core/ListQueue.h"
#include "Core/Vector.h"
#include "Renderer/SubmissionQueueProgram.h"
#include "EC/Cutscene/Actor/ClipRecord.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Multithreading/SynchSafePointer.h"
#include "Resource.h"
#include "TexManager/TexturePool.h"

typedef Multithreading::SynchSafePointer<GraphicsStructures::Morph> MorphPointer;
typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;
typedef ECBase::ECHashMap<ECBase::ECString *, Resource *> ResourceMap;

// The executable also has a separate string-array accessor COMDAT with a
// different default element.
// FUNCTION: 0x004560F0
template <> void *ECBase::ECDynArray<ECBase::ECString>::At(unsigned int index)
{
    return GetOrDefault(index);
}

// FUNCTION: 0x0046DCB0
template <class T> void Core::Vector::VectorRemoveValueUnordered(const T &value)
{
    std::vector<T> &items = *reinterpret_cast<std::vector<T> *>(this);
    typename std::vector<T>::iterator it = std::find(items.begin(), items.end(), value);
    if (it != items.end())
    {
        *it = items.back();
        items.resize(items.size() - 1, T());
    }
}

template void Core::Vector::VectorRemoveValueUnordered<unsigned int>(const unsigned int &);

// FUNCTION: 0x004CD610 ECBase::ECHashMap::GetValue
template Resource *&ResourceMap::GetValue(ResourceMap::Cursor &);

// FUNCTION: 0x00574D10 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph>>::Back
template MorphPointer &ECBase::ECDynArray<MorphPointer>::Back();

// FUNCTION: 0x00574D70 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::Back
template BlueprintPointer &ECBase::ECDynArray<BlueprintPointer>::Back();

// FUNCTION: 0x005B7170
template <> void *ECBase::ECDynArray<std::pair<ECBase::ECString, ECBase::ECString> >::At(unsigned int index)
{
    return GetOrDefault(index);
}

// FUNCTION: 0x006807B0 Core::Vector::VectorReserveIfLarger<unsigned char>
template <class T> void Core::Vector::VectorReserveIfLarger(unsigned int size)
{
    std::vector<T> &items = *reinterpret_cast<std::vector<T> *>(this);
    if (size > items.size())
    {
        items.reserve(size);
    }
}
template void Core::Vector::VectorReserveIfLarger<unsigned char>(unsigned int);

// FUNCTION: 0x00745230 Core::ListQueue<unsigned int>::ListRemoveValue
template void Core::ListQueue<unsigned int>::ListRemoveValue(const unsigned int *);

// FUNCTION: 0x0079A190
template <> int *Core::ListQueue<int>::DerefValidListIterator(ECBase::ECList<int>::Cursor *cursor)
{
    return cursor->second ? &*cursor->first : &this->unkC;
}

// FUNCTION: 0x007D67E0 Core::Vector::VectorReserveIfLarger<EC::Cutscene::Actor::ClipRecord>
template void Core::Vector::VectorReserveIfLarger<EC::Cutscene::Actor::ClipRecord>(unsigned int);

// FUNCTION: 0x00847E80 ECBase::ECDynArray::VectorEraseAt
template <class T> void ECBase::ECDynArray<T>::VectorEraseAt(unsigned int index)
{
    if (index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

template void ECBase::ECDynArray<TexManager::PoolEntry>::VectorEraseAt(unsigned int);

// From src/Core/0x00A56370_Core_PointerArray_Free.cpp
// Candidate for 0x00A56370 Core::PointerArray::Free. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

#include "Core/PointerArray.h"

class Owner
{
  public:
    int unk0;
    Core::PointerArray arr; // at +4
    void Forward();
};

// FUNCTION: 0x00A56370
void Owner::Forward()
{
    arr.Free();
}

// From src/Core/0x00867740_Core_VectorClear.cpp
// The library's element type is a 12-byte placeholder (Elem12): only the
// vector's code is in the exe.
struct VectorClearElem12
{
    int d[3];
};

// FUNCTION: 0x00867740
template <class T> void Core::VectorHolder::VectorClear(bool release)
{
    std::vector<T> &v = *(std::vector<T> *)this;
    if (release)
    {
        v.erase(v.begin(), v.end());
        std::vector<T>().swap(v);
    }
    else
    {
        if (!v.empty())
        {
            v.resize(0);
        }
    }
}

template void Core::VectorHolder::VectorClear<VectorClearElem12>(bool);
