#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"

// From src/Online/0x0047C180_OnlineFeatures_SaveProfileOfferList.cpp

// FUNCTION: 0x0047C180
void OnlineFeatures::SaveProfileOfferList(Gff4::BlockRef* root)
{
    if (offerMgr == 0)
        return;
    ECBase::ECDynArray<AddInItem>* offers = offerMgr->GetAddInItems();
    Gff4::BlockRef list;
    root->GetStructListField(&list, 0x65f5);
    if (offers == 0 || list.block == 0)
        return;
    int count = (int)offers->InlineSize();
    list.ResizeList(count);
    for (int index = 0; index < count; ++index) {
        Gff4::BlockRef entry;
        list.GetStructListElement(&entry, index);
        if (entry.block) {
            entry.SetStringById(0x65f6, &static_cast<AddInItem*>(offers->At(index))->w38);
            unsigned char seen = static_cast<AddInItem*>(offers->At(index))->unk1a4;
            entry.SetUInt8(0x65f7, &seen);
        }
    }
}

// From src/Online/0x0047F3B0_OnlineFeatures_LoadProfileOfferList.cpp
// FUNCTION: 0x0047F3B0
void OnlineFeatures::LoadProfileOfferList()
{
    if (file6F10 == 0) {
        return;
    }
    Gff4::BlockRef root = file6F10->GetRootRef();
    if (offerMgr == 0) {
        return;
    }
    ECBase::ECDynArray<AddInItem>* arr = offerMgr->GetAddInItems();
    Gff4::BlockRef list;
    root.GetStructListField(&list, 0x65f5);
    if (arr == 0 || list.block == 0) {
        return;
    }
    int count = (int)arr->GetCount();
    int listCount = (int)list.GetListCount();
    for (int k = 0; k < listCount; ++k) {
        for (int j = 0; j < count; ++j) {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, k);
            ECBase::ECString name = elem.GetStringById(0x65f6, ECBase::ECString());
            if (name == (*arr)[j].w38) {
                (*arr)[j].unk1a4 = elem.GetUInt8(0x65f7, reinterpret_cast<unsigned char*>(&ECBase::ECString())) != 0;
            }
        }
    }
}
