#include "../../include/ItemFilter.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

ItemFilter::ItemFilter() {}

namespace ECBase {

}

// From src/GUI/0x0080E090_ItemFilter_IsCraftingItem.cpp
// FUNCTION: 0x0080E090
bool ItemFilter::IsCraftingItem(void* item)
{
    ECBase::ECString* tag = reinterpret_cast<ECBase::ECString*>(reinterpret_cast<char*>(item) + 0xb8);
    return tag->Find(L"_im_cft", 0) == 3;
}

