#include "ECBase/ECString.h"
#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"
// Candidate for 0x0047BDF0 OnlineFeatures::RemoveCurrentAccountProfile. Check: python tools/daocheck.py <this file>



class OnlineFeatures {
public:
    bool RemoveCurrentAccountProfile();
private:
    char pad0[0x6C58];
    ECBase::ECString unk6C58;
    char pad1[0x6F10 - 0x6C58 - sizeof(ECBase::ECString)];
    Gff4::RootedFile* file6F10;
};

// FUNCTION: 0x0047BDF0
bool OnlineFeatures::RemoveCurrentAccountProfile()
{
    if (file6F10 != 0) {
        Gff4::BlockRef root = file6F10->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x6593);
            if (list.block != 0) {
                unsigned int index = 0;
                if (index < list.GetListCount()) {
                    do {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.block != 0) {
                            ECBase::ECString value = elem.GetStringById(0x6594, ECBase::ECString());
                            if (value == unk6C58) {
                                list.RemoveListElement(index);
                                unk6C58.Assign(L"");
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    unk6C58.Assign(L"");
    return false;
}


