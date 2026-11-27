// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLog.h"
#include "gfx/GFxASString.h"

bool operator==(GASStringNode* node, const GASStringKey& key);

// FUNCTION: 0x0097FED0 std::ghash_set<GASStringKey>::find_index_core
template ptrdiff_t GASStringNodeHash::base_class::find_index_core<GASStringKey>(const GASStringKey&, size_t) const;

// From src/ThirdParty_Scaleform/0x0097FFD0_FUN_0097FFD0.cpp
// FUNCTION: 0x0097FFD0 std::ghash_set::remove_alt
template void GASStringNodeHash::base_class::remove_alt<GASStringNode*>(GASStringNode* const&);

// FUNCTION: 0x00980180 std::ghash_set<GASStringNode>::set_raw_capacity
template void GASStringNodeHash::base_class::set_raw_capacity(size_t);

// FUNCTION: 0x009804E0
GASStringNode* GASStringManager::CreateStringNode(const wchar_t* text)
{
    GFxString bytes;
    bytes = text;
    return CreateStringNode(bytes.ToCStr(), bytes.GetSize());
}
