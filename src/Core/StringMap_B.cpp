#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Morph.h"
#include "Math/VectorUA4f.h"
#include "VC8StringOperations.h"

// Bucket B (/Z7) explicit instantiations split out from StringMap.cpp so
// Bucket B hash_map/StringMap methods do not fold with Bucket A instantiations.

typedef StringMap<unsigned int, ECBase::ECString> UIntStringMap;

typedef ECBase::ECDynArray<Math::VectorUA4f> MorphParameterArray;

typedef StringMap<MorphParameterArray, ECBase::ECString> MorphParameterMap;

typedef stdext::_Hmap_traits<ECBase::ECString, unsigned int, UIntStringMap::Map::key_compare,
                             UIntStringMap::Map::allocator_type, false>
    UIntStringMapTraits;

typedef stdext::_Hmap_traits<ECBase::ECString, MorphParameterArray, MorphParameterMap::Map::key_compare,
                             MorphParameterMap::Map::allocator_type, false>
    MorphParameterTraits;

template <> __forceinline UIntStringMapTraits::_Hmap_traits(const key_compare &) : comp()
{
}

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

template __declspec(noinline) stdext::_Hash<UIntStringMapTraits>::_Hash(const UIntStringMap::Map::key_compare &,
                                                                        const UIntStringMap::Map::allocator_type &);

typedef StringMap<int, ECBase::ECString>::Map IntKeyMap;

// FUNCTION: 0x00519FD0 stdext::_Hash<>::erase
template __declspec(noinline) IntKeyMap::size_type IntKeyMap::_Mybase::erase(const ECBase::ECString &);

// The library's hash_map::erase(key) (0x00519FD0) and operator[] (0x0056AF20) for the engine's
// string-keyed maps: out of line, one instance per map type, defined here where the string hash is.

namespace FacialAnimation
{
class FacialAnimationBlueprint;

} // namespace FacialAnimation

namespace OC3Ent
{
namespace Face
{
class FxAnimSet;

} // namespace Face
} // namespace OC3Ent
typedef StringMap<FacialAnimation::FacialAnimationBlueprint *, ECBase::ECString>::Map BlueprintKeyMap;

typedef StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString>::Map AnimSetKeyMap;

typedef StringMap<void *, ECBase::ECString>::Map PointerKeyMap;

// FUNCTION: 0x00569BA0 StringMap<GraphicsStructures::Morph::NodeInfo,ECBase::ECString>::GetValueOrDefault
template const GraphicsStructures::Morph::NodeInfo &GraphicsStructures::Morph::NodeMap::GetValueOrDefault(
    const GraphicsStructures::Morph::NodeMap::ConstCursor &) const;

template __declspec(noinline) BlueprintKeyMap::size_type BlueprintKeyMap::_Mybase::erase(const ECBase::ECString &);

template __declspec(noinline) AnimSetKeyMap::size_type AnimSetKeyMap::_Mybase::erase(const ECBase::ECString &);

template __declspec(noinline) PointerKeyMap::size_type PointerKeyMap::_Mybase::erase(const ECBase::ECString &);

// FUNCTION: 0x0056A2A0 StringMap<GraphicsStructures::Morph::NodeInfo,ECBase::ECString>::~StringMap
template GraphicsStructures::Morph::NodeMap::~StringMap();

template <> UIntStringMap::StringMap(unsigned int value);

template <>
bool StringMap<MorphParameterMap, ECBase::ECString>::Insert(const ECBase::ECString &key,
                                                            const MorphParameterMap &value);

template <> bool MorphParameterMap::Insert(const ECBase::ECString &key, const MorphParameterArray &value);

// The list nodes store the string first, followed by the unsigned value.
// The hash traits copy no state, as in the other engine hash maps.
typedef ECBase::ECHashMap<ECBase::ECString, unsigned int> IndexedStringMap;

typedef IndexedStringMap::Base::_Mybase IndexedStringHash;

// FUNCTION: 0x0056A470 stdext::_Hash<ECHashParams,ECString>::_Copy
template __declspec(noinline) void IndexedStringHash::_Copy(const IndexedStringHash &);

// FUNCTION: 0x0056ACE0 stdext::_Hash<ECHashParams,ECString>::_Hash
template __declspec(noinline) IndexedStringHash::_Hash(const IndexedStringHash &);

// FUNCTION: 0x0056AF20 stdext::hash_map<ECString,Morph::NodeInfo>::operator[]
template __declspec(noinline) GraphicsStructures::Morph::NodeInfo &GraphicsStructures::Morph::NodeMap::Map::operator[](
    const ECBase::ECString &);

// FUNCTION: 0x0056C470 ECBase::ECHashMap<ECBase::ECString,unsigned int>::ECHashMap
template IndexedStringMap::ECHashMap(const IndexedStringMap &);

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

// FUNCTION: 0x00570AA0
template <>
inline __declspec(noinline) bool StringMap<MorphParameterMap, ECBase::ECString>::Insert(const ECBase::ECString &key,
                                                                                        const MorphParameterMap &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x0084A7D0
template <> inline __declspec(noinline) UIntStringMap::StringMap(unsigned int value) : defaultValue(value)
{
}

void dao_emit_StringMap_B_specs(MorphParameterMap *mp, StringMap<MorphParameterMap, ECBase::ECString> *mpm,
                                UIntStringMap *usm, const ECBase::ECString &key, const MorphParameterArray &arr,
                                const MorphParameterMap &mpVal, unsigned int u)
{
    mp->Insert(key, arr);
    mpm->Insert(key, mpVal);
    new (usm) UIntStringMap(u);
}
