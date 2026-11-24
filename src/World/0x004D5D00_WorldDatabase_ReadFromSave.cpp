#include "Gff4/BlockRef.h"
#include "WorldDatabase/IdPool.h"

namespace WorldDatabase {
class WorldDatabase {
public:
    char pad0[0x30];
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
    void ReadFromSave(Gff4::BlockRef* saveRef);
};

// FUNCTION: 0x004D5D00
void WorldDatabase::ReadFromSave(Gff4::BlockRef* saveRef)
{
    if (saveRef->block != 0) {
        Gff4::BlockRef list;
        saveRef->GetStructListField(&list, 0x4074);
        if (list.block != 0) {
            unsigned int count = list.GetListCount();
            unsigned int index = 0;
            if (count > 0) {
                unsigned int tmp = 0xffffffff;
                do {
                    unsigned int buf[3];
                    Gff4::BlockRef* __restrict p = (Gff4::BlockRef*)list.GetStructListElement(buf, index);
                    Gff4::BlockRef e = *p;
                    unsigned int type = e.GetRawDword(0x4075, &tmp);
                    if (type == 1) {
                        idPoolGroup1->Load(&e);
                    } else if (type == 0) {
                        idPoolGroup0->Load(&e);
                    } else if (type == 2) {
                        idPoolGroup2->Load(&e);
                    }
                    index = index + 1;
                } while (index < count);
            }
        }
    }
}
}
