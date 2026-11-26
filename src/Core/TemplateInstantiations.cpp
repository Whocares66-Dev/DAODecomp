#include "Renderer/ObjectNodeLightReference.h"
#include "General/SafePointerBodies.h"
#include "HttpManager.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"
#include "Map.h"
#include "ECBase/ECDynArray.h"
#include "Math/Float4.h"
#include <map>
#include "Math/VectorUA4f.h"
#include <hash_map>
#include "ECBase/ECHashMap.h"
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "CooldownEntry.h"
#include "ECBase/ECList.h"
#include <algorithm>
#include <vector>
#include <set>
#include "Math/Vector4f.h"

struct Compare : stdext::hash_compare<unsigned int> { Compare& operator=(const Compare&) { return *this; } };
typedef stdext::_Hmap_traits<unsigned int, int, Compare, std::allocator<std::pair<const unsigned int, int> >, false> Traits;

namespace SmartData { class IAttribute; }

template<class K, class V, class P> void __cdecl ECBase::ECHashMap<K, V, P>::Insert(K key, V value)
{
    if (!this->empty()) {
        if (this->find(key) != this->end())
            return;
    }
    this->insert(std::pair<K, V>(key, value));
}

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    void FUN_004571A0(unsigned int n);
    template<class T> void VectorReserveIfLarger(unsigned int size);
};

// ECDynArray<OnlineRec84>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).

// The address library's OnlineRec84 (OnlineFeatures' game records): no header yet; 0x84 bytes, the stride this divides by.
struct OnlineRec84 {
    char pad[0x84];
};
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

// ECDynArray<OnlineRec24>::RemoveAt: erases the element at index when the index is in range (the start tested first).

template<class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4; 0 bytes differ across all 201 bytes, including the out-of-line block. NAME: 0x005011F0 Map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::erase(iterator) cannot be right because the byte-identical caller is the real VC8 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::erase(iterator,iterator), instantiated from <map>, and its call is to the corresponding std::_Tree::erase(iterator); the neighboring _Erase is already named std::_Tree. The earlier attempt independently found the same result.
namespace Math {  }

// ECList<CooldownEntry*>::Contains (one folded body for 4-byte elements: CooldownManager's lists, the scene's object
// queue, the cameras' followed objects): whether the element at value is in the list (std::find 0x0071C210, out of line).

template<class T> bool ECBase::ECList<T>::Contains(void* value)
{
    if (this->empty()) {
        return false;
    }
    return std::find(this->begin(), this->end(), *(const T*)value) != this->end();
}

struct Elem8 { int a; int b; Elem8() : a(0), b(0) {} };

template<class T> class DefaultSet {
public:
 typedef typename std::set<T>::iterator Iterator;
 struct Cursor { Iterator first; bool second; };
 std::set<T> tree;
 T* defaultValue;
 const T& Begin(Cursor* out);
};

namespace ECBase {
template <class T>
struct ECStaticArray {
    T* data;
    unsigned int count;
    static T s_default;
    void* At(unsigned int index);
};
}

// From src/Core/0x00462920_General_SafePointer_Reset.cpp
// FUNCTION: 0x00462920 General::SafePointer<Renderer::ObjectNodeLightReference>::Reset
template void General::SafePointer<Renderer::ObjectNodeLightReference>::Reset();

// From src/Core/0x0046A5E0_General_SafePointer_MakeWeak.cpp
// FUNCTION: 0x0046A5E0 General::SafePointer<Renderer::ObjectNodeLightReference>::MakeWeak
template void General::SafePointer<Renderer::ObjectNodeLightReference>::MakeWeak();

// From src/Core/0x00485450_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x00485450 ECBase::ECDynArray<OnlineRec24>::Clear
template void ECBase::ECDynArray<OnlineRec24>::Clear(bool);

// From src/Core/0x004F71A0_Multithreading_SynchSafePointer_SynchSafePointer.cpp
// FUNCTION: 0x004F71A0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(const Multithreading::SynchSafePointer<GraphicsStructures::Morph>&);

// From src/Core/0x00501CC0_Map__Tidy.cpp
// FUNCTION: 0x00501CC0 std::_Tree<>::_Tidy
template void std::_Tree<std::_Tmap_traits<unsigned int, ECBase::ECDynArray<Math::Float4>, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, ECBase::ECDynArray<Math::Float4> > >, false> >::_Tidy();

// From src/Core/0x00502060_Map_insert_hint_value.cpp
// FUNCTION: 0x00502060 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::insert
template class std::map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f> >;

// From src/Core/0x005026F0_Map_operator.cpp
// FUNCTION: 0x005026F0 Map::operator=
template class Map<unsigned int, ECBase::ECDynArray<Math::Float4> >;

// From src/Core/0x0050BA70_ECBase_ECDynArray_RemoveAtSwap.cpp
// FUNCTION: 0x0050BA70 ECBase::ECDynArray<void*>::RemoveAtSwap
template void ECBase::ECDynArray<void*>::RemoveAtSwap(unsigned int);

// From src/Core/0x00538F30_Multithreading_SynchSafePointer_Release.cpp
// FUNCTION: 0x00538F30 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Release
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Release();

// From src/Core/0x00541980_ECBase_ECDynArray_operator.cpp
// FUNCTION: 0x00541980 ECBase::ECDynArray<unsigned int>::operator=
template ECBase::ECDynArray<unsigned int>& ECBase::ECDynArray<unsigned int>::operator=(const ECBase::ECDynArray<unsigned int>&);

// From src/Core/0x0040ABF0_ECBase_ECHashMap_operator.cpp
// FUNCTION: 0x0040ABF0 stdext::_Hash::_Copy
template class stdext::_Hash<Traits>;

// From src/Core/0x00413100_ECBase_ECHashMap_Insert.cpp
// FUNCTION: 0x00413100 ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>::Insert
template void __cdecl ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >::Insert(unsigned int, SmartData::IAttribute*);

// From src/Core/0x004572A0_Core_VectorReserveIfLarger.cpp
// FUNCTION: 0x004572A0
template<class T> void Core::VectorReserveIfLarger(unsigned int size)
{
    int count;
    if (this->begin == 0) {
        count = 0;
    } else {
        count = (this->end - this->begin) >> 2;
    }
    if (size > count) {
        this->FUN_004571A0(size);
    }
}

template void Core::VectorReserveIfLarger<unsigned int>(unsigned int);

// From src/Core/0x00474F30_ECBase_ECDynArray_GetCount.cpp
// FUNCTION: 0x00474F30 ECBase::ECDynArray<OnlineRec84>::GetCount
template unsigned int ECBase::ECDynArray<OnlineRec84>::GetCount();

// From src/Core/0x00482290_ECBase_ECDynArray_RemoveAt.cpp
// FUNCTION: 0x00482290 ECBase::ECDynArray<OnlineRec24>::RemoveAt
template void ECBase::ECDynArray<OnlineRec24>::RemoveAt(unsigned int);

// From src/Core/0x00501610_Map_erase_first_last.cpp
// FUNCTION: 0x00501610 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::erase
 template class std::map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f> >;

// From src/Core/0x00538ED0_ECBase_ECList_Contains.cpp
// FUNCTION: 0x00538ED0 ECBase::ECList<CooldownEntry*>::Contains
template bool ECBase::ECList<CooldownEntry*>::Contains(void*);

// From src/Core/0x005E3720_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x005E3720 ECBase::ECDynArray<Elem8>::Clear
template void ECBase::ECDynArray<Elem8>::Clear(bool release);

// From src/Core/0x006AD480_DefaultSet_Begin.cpp
// FUNCTION: 0x006AD480
 template<class T> const T& DefaultSet<T>::Begin(Cursor* out) {
 if (tree.empty()) { out->second=false; return *defaultValue; }
 out->first=tree.begin(); out->second=true; return *out->first;
}
template class DefaultSet<int>;

// From src/Core/0x0074BF90_ECBase_ECStaticArray_At.cpp
// FUNCTION: 0x0074BF90
void* ECBase::ECStaticArray<Math::Vector4f>::At(unsigned int index)
{
    if (index >= count)
        return &s_default;
    return data + index;
}
