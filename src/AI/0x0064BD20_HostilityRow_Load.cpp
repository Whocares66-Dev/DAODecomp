namespace Gff4 {
class BlockRef {
public:
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
    void* GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    unsigned int GetListCount();
    unsigned int GetListElementDword(int n);
};
}

class HostilityRow {
public:
    void AddHostileGroup(unsigned int group);
    void Load(void* saveStruct);
    int unk0;
    int unk4;
};

// FUNCTION: 0x0064BD20
void HostilityRow::Load(void* saveStruct) {
    Gff4::BlockRef* r = (Gff4::BlockRef*)saveStruct;
    if (*(int*)saveStruct != 0) {
        unsigned int tmp = (unsigned int)unk0;
        unk0 = (int)r->GetRawDword(0x4043, &tmp);
        int sub[3];
        r->GetStructFieldRef(sub, 0x4044);
        if (sub[0] != 0) {
            Gff4::BlockRef* list = (Gff4::BlockRef*)sub;
            unsigned int count = list->GetListCount();
            unsigned int n = 0;
            if (count > 0) {
                do {
                    unsigned int group = list->GetListElementDword(n);
                    AddHostileGroup(group);
                    n = n + 1;
                } while (n < count);
            }
        }
    }
}
