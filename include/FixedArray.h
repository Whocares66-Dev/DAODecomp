#pragma once
#include "Core/PointerArray.h"

// A heap array of a fixed count: {data +0, count +4} (Core::PointerArray).
// Constructor 0x00455B30 (FixedArray<unsigned int>, value-initialised
// elements), Resize 0x007CB2F0. No destructor of its own in the exe: every
// owner's destructor calls Core::PointerArray::Free (0x005C8CA0) on it directly
// (~ClusterEntry 0x00669E60, ~AttackRecordList 0x00697150), so it is inline.
template <class T> class FixedArray : public Core::PointerArray
{
  public:
    FixedArray(unsigned int count = 0);
    FixedArray(const FixedArray &other);
    ~FixedArray() throw()
    {
        Free();
    }
    // 0x007CB2F0 (<unsigned int>), 0x007CB370 (<std::pair<unsigned int,float>>):
    // new T[count] zeroed, the first min(count, old) elements copied, the old
    // storage freed; ret 4.
    void Copy(const FixedArray &source, unsigned int count); // 0x00750FD0 (unsigned int)
    void Resize(unsigned int count);
    // deletes each element and clears its slot (0x0074D470, <Pathfinding::AreaGridEntry*>)
    void DeleteElements();

    T *Data() const
    {
        return static_cast<T *>(data);
    }
    // The data word through the folded out-of-line getter 0x004621C0
    // (Stub::GetDword_0x0, mov eax,[ecx]): IAreaLayout::FindRoomById 0x005C8C5E
    // calls it on the rooms.
    T *GetData();
    unsigned int Size() const
    {
        return count;
    }
    // The element, or the static default past the end, as owners read it inline
    // (~AttackRecordList 0x00697150 and AttackRecordList::Get 0x00697220 take
    // &s_default, FixedArray<AttackRecord*>::s_default 0x00C35340).
    T *At(unsigned int i) const
    {
        return i >= count ? &s_default : &Data()[i];
    }
    // The same lookup by reference, the out-of-range read landing on s_default
    // (the emitter times in ActionPlayAnimation::ActionPlayAnimation 0x007DB2F8
    // and Update 0x007DB808 load the data word into a register of its own).
    __forceinline T &operator[](unsigned int i)
    {
        return i >= count ? s_default : static_cast<T *>(data)[i];
    }
    static T s_default;
};

template <class T> T FixedArray<T>::s_default;
