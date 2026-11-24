#include "Gff4/BlockRef.h"
// IdPool.h supplies the scalar BlockRef operations. Add the layout and list
// operations here, as in WorldDatabase::ReadFromSave.

#define GetRawDword \
    unk4; \
    unsigned int offset; \
    BlockRef* GetStructListField(BlockRef* out, unsigned int id); \
    void ResizeList(unsigned int count); \
    void* GetStructListElement(void* out, unsigned int index); \
    unsigned int GetRawDword
#define SetUInt32 *block; void SetUInt32
#include "WorldDatabase/IdPool.h"
#undef SetUInt32
#undef GetRawDword

namespace WorldDatabase {
class WorldDatabase {
public:
    void WriteToSave(Gff4::BlockRef* saveRef);
private:
    char pad0[0x30];
public:
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D5AD0
void WorldDatabase::WriteToSave(Gff4::BlockRef* saveRef)
{
    Gff4::BlockRef list;
    unsigned int local_24[3];
    unsigned int local_c[3];
    if (saveRef->block != 0) {
        saveRef->GetStructListField(&list, 0x4074);
        if (list.block != 0) {
            list.ResizeList(3);
            list.GetStructListElement(local_24, 0);
            idPoolGroup1->Save((Gff4::BlockRef*)local_24, 1);
            unsigned int* p = (unsigned int*)list.GetStructListElement(local_c, 1);
            local_24[0] = p[0];
            local_24[1] = p[1];
            local_24[2] = p[2];
            idPoolGroup0->Save((Gff4::BlockRef*)local_24, 0);
            p = (unsigned int*)list.GetStructListElement(local_c, 2);
            local_24[0] = p[0];
            local_24[1] = p[1];
            local_24[2] = p[2];
            idPoolGroup2->Save((Gff4::BlockRef*)local_24, 2);
        }
    }
}
}
