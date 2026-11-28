// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLog.h"
#include "gfx/GFxASString.h"

// FUNCTION: 0x00980180 std::ghash_set<GASStringNode>::set_raw_capacity
template void GASStringNodeHash::base_class::set_raw_capacity(size_t);

// FUNCTION: 0x009804E0
GASStringNode *GASStringManager::CreateStringNode(const wchar_t *text)
{
    GFxString bytes;
    bytes = text;
    return CreateStringNode(bytes.ToCStr(), bytes.GetSize());
}
