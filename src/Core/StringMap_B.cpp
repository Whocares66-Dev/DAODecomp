#include "PCH/CorePCH.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"
#include "VC8StringOperations.h"

typedef ECBase::ECDynArray<Math::VectorUA4f> MorphParameterArray;
typedef StringMap<MorphParameterArray, ECBase::ECString> MorphParameterMap;
typedef stdext::_Hmap_traits<ECBase::ECString, MorphParameterArray, MorphParameterMap::Map::key_compare,
                             MorphParameterMap::Map::allocator_type, false>
    MorphParameterTraits;

template <> __forceinline MorphParameterTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <> inline void stdext::_Hash<MorphParameterTraits>::_Copy(const _Myt &_Right)
{
    _Vec.resize(_Right._Vec.size(), end());
    _Mask = _Right._Mask;
    _Maxidx = _Right._Maxidx;
    _List.clear();

    try
    {
        _List.insert(end(), _Right._List.begin(), _Right._List.end());
    }
    catch (...)
    {
        _List.clear();
        std::fill(_Vec.begin(), _Vec.end(), end());
        throw;
    }

    iterator _Whereto = begin();
    const_iterator _Wherefrom = _Right.begin();
    for (size_type _Bucket = 0; _Bucket < _Vec.size();)
        if (_Right._Vec[_Bucket] == _Wherefrom)
            _Vec[_Bucket] = _Whereto, ++_Bucket;
        else
            ++_Whereto, ++_Wherefrom;
}

// FUNCTION: 0x0056DE80 StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>::~StringMap
template StringMap<MorphParameterArray, ECBase::ECString>::~StringMap();

// FUNCTION: 0x0056E2F0 stdext::_Hash<ECString,ECDynArray<VectorUA4f>>::insert
template __declspec(noinline) MorphParameterMap::Cursor MorphParameterMap::Map::_Mybase::insert(
    const MorphParameterMap::Map::value_type &);

// FUNCTION: 0x0056EA70
template <>
inline __declspec(noinline) bool MorphParameterMap::Insert(const ECBase::ECString &key,
                                                           const MorphParameterArray &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

extern __declspec(selectany) bool (MorphParameterMap::*const g_emit_MorphParam_Insert)(
    const ECBase::ECString &, const MorphParameterArray &) = &MorphParameterMap::Insert;
