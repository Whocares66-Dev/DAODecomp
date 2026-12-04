#include "StringMap.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

typedef ECBase::ECDynArray<Math::VectorUA4f> MorphParameterArray;
typedef StringMap<MorphParameterArray, ECBase::ECString> MorphParameterMap;
typedef MorphParameterMap::Map MorphParameterTable;

typedef stdext::_Hmap_traits<ECBase::ECString, MorphParameterArray, MorphParameterTable::key_compare,
                             MorphParameterTable::allocator_type, false>
    MorphParameterTraits;

// These constructors use out-of-line table cleanup. StringMap.cpp inlines
// the cleanup in the StringMap destructor.
template __declspec(noinline) MorphParameterTable::hash_map(const MorphParameterTable &);
template __declspec(noinline) MorphParameterTable::~hash_map();

template __declspec(noinline) std::vector<Math::VectorUA4f>::~vector();
template __forceinline MorphParameterArray::~ECDynArray();

// The comparator carries no state. Default construction avoids an empty
// comparator copy and lets VC8 reuse the incoming parameter slot.
template <> inline __declspec(noinline) MorphParameterTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template __declspec(noinline) MorphParameterTable::hash_map(const key_compare &, const allocator_type &);

// FUNCTION: 0x0056DE00
template <>
inline __declspec(noinline) MorphParameterMap::StringMap(MorphParameterArray value)
    : map(Map::key_compare(), Map::allocator_type()), defaultValue(value)
{
}

// FUNCTION: 0x0056EDF0
template <>
inline __declspec(noinline) MorphParameterMap::StringMap(const MorphParameterMap &other)
    : map(other.map), defaultValue(0u)
{
}

void dao_emit_StringMapMorphParameters_ctors(MorphParameterMap *dst1, MorphParameterMap *dst2,
                                             const MorphParameterArray &arr, const MorphParameterMap &other)
{
    new (dst1) MorphParameterMap(arr);
    new (dst2) MorphParameterMap(other);
}
