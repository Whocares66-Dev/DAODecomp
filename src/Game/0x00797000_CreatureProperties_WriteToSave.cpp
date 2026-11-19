namespace Gff4 {
class BlockRef {
public:
    bool HasField(unsigned int id);
    void* GetGenericListField(void* out, unsigned int id);
};
}

struct ListHandle {
    int a;
    int b;
    int c;
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};
}

class CreatureProperty;

class CreatureProperties {
public:
    void WriteToSaveList(void* listHandle, void* properties);
    char pad0[0x10];
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    static ECBase::ECDynArray<CreatureProperty*> s_partyProperties;
    void WriteToSave(void* saveStruct, bool isHero);
};

// FUNCTION: 0x00797000
void CreatureProperties::WriteToSave(void* saveStruct, bool isHero)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    ListHandle local;
    blk->GetGenericListField(&local, 0x3fde);
    WriteToSaveList(&local, this);
    if (blk->HasField(0x3fdf)) {
        ListHandle tmp;
        ListHandle* src = (ListHandle*)blk->GetGenericListField(&tmp, 0x3fdf);
        local = *src;
        WriteToSaveList(&local, &heroicProperties);
    }
    if (blk->HasField(0x3fe0) && isHero) {
        ListHandle tmp;
        ListHandle* src = (ListHandle*)blk->GetGenericListField(&tmp, 0x3fe0);
        local = *src;
        WriteToSaveList(&local, &s_partyProperties);
    }
}
