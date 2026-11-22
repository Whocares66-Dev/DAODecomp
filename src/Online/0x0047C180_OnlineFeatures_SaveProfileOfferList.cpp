#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

struct AddInItem {
    char pad0[0x38];
    ECBase::ECString name;
    char pad54[0x1a4 - 0x54];
    unsigned char flag1a4;
    char pad1a5[0x1d0 - 0x1a5];
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* cap;
    T& At(unsigned int index);
    __forceinline unsigned int GetCount() const {
        return !first ? 0 : static_cast<unsigned int>(last - first);
    }
};
}

namespace Gff4 {
class Block;
class BlockRef {
public:
    Block* block;
    unsigned int unk4;
    unsigned int offset;
    BlockRef GetStructListField(unsigned int id);
    BlockRef GetStructListElement(unsigned int index);
    void ResizeList(unsigned int count);
    void SetStringById(unsigned int id, const ECBase::ECString& text);
    void SetUInt8(unsigned int id, const unsigned char& value);
};
}

typedef ECBase::ECDynArray<AddInItem> AddInArray;

class OfferManager {
public:
    AddInArray* GetAddInItems();
};

class OnlineFeatures {
public:
    void SaveProfileOfferList(Gff4::BlockRef* root);
private:
    char pad0[0x6d1c];
    OfferManager* offerMgr;
};

// FUNCTION: 0x0047C180
void OnlineFeatures::SaveProfileOfferList(Gff4::BlockRef* root)
{
    if (offerMgr == 0)
        return;
    AddInArray* offers = offerMgr->GetAddInItems();
    Gff4::BlockRef list = root->GetStructListField(0x65f5);
    if (offers == 0 || list.block == 0)
        return;
    int count = offers->GetCount();
    list.ResizeList(count);
    for (int index = 0; index < count; ++index) {
        Gff4::BlockRef entry = list.GetStructListElement(index);
        if (entry.block) {
            entry.SetStringById(0x65f6, offers->At(index).name);
            unsigned char seen = offers->At(index).flag1a4;
            entry.SetUInt8(0x65f7, seen);
        }
    }
}
