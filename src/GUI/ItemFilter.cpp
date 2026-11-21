#include "../../include/ItemFilter.h"

ItemFilter::ItemFilter() {}

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, int pos);
};
}

// From src/GUI/0x0080E090_ItemFilter_IsCraftingItem.cpp
// FUNCTION: 0x0080E090
bool ItemFilter::IsCraftingItem(void* item)
{
    ECBase::ECString* tag = reinterpret_cast<ECBase::ECString*>(reinterpret_cast<char*>(item) + 0xb8);
    return tag->Find(L"_im_cft", 0) == 3;
}

