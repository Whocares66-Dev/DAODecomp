// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxStringHash.h"
#include "gfx/GFxObject.h"
#include "gfx/Text/GFxStyledText.h"
#include "gfx/GFxAction.h"

struct GFxTextLinkFormat
{
    GPtr<GFxTextFormat> pFormat;
    UInt32 unk4;
    UInt32 unk8;

    bool operator==(const GFxTextLinkFormat& o) const
    {
        return pFormat == o.pFormat && unk4 == o.unk4 && unk8 == o.unk8;
    }
};

struct GASLazyClassFactory
{
    typedef GASFunctionRef (*CreateFunc)(GASGlobalContext*);
    CreateFunc pCreateFunc;
    GPtr<GASObject> pOwner;
};

typedef GASStringHash<GASLazyClassFactory> LazyClassHash;
typedef GTL::ghash_node<GASString, GASLazyClassFactory, GASStringHashFunctor> LazyClassNode;

// From src/ThirdParty_Scaleform/0x00924690_FUN_00924690.cpp
// FUNCTION: 0x00924690 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<GPtr<GRefCountBaseImpl> >::container::find_index_core<GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref&, size_t) const;

// From src/ThirdParty_Scaleform/0x009247B0_FUN_009247B0.cpp
// FUNCTION: 0x009247B0 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<GPtr<GRefCountBaseImpl> >::container::find_index_core<GFxString>(const GFxString&, size_t) const;

// From src/ThirdParty_Scaleform/0x00924F90_FUN_00924F90.cpp
// FUNCTION: 0x00924F90 std::ghash_set::clear
template void GASObject::MemberHash::container::clear();

// From src/ThirdParty_Scaleform/0x00926390_FUN_00926390.cpp
// FUNCTION: 0x00926390 std::ghash_set::clear
template void GASObject::WatchpointHash::container::clear();

// From src/ThirdParty_Scaleform/0x00926F50_FUN_00926F50.cpp
// FUNCTION: 0x00926F50 std::ghash_set::set_raw_capacity
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x00927730_FUN_00927730.cpp
// FUNCTION: 0x00927730 GRangeDataArray<GFxTextLinkFormat>::SetRange
template void GRangeDataArray<GFxTextLinkFormat>::SetRange(const GTypedRangeData& range);

// From src/ThirdParty_Scaleform/0x00927C90_FUN_00927C90.cpp
// FUNCTION: 0x00927C90 std::ghash_set::add
template void LazyClassHash::container::add<LazyClassNode::node_ref>(const LazyClassNode::node_ref&, size_t);
