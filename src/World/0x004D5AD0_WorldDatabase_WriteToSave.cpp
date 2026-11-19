namespace Gff4 {
class BlockRef {
public:
    int pad[3];
    void GetStructListField(void* out, unsigned int id);
    void ResizeList(unsigned int count);
    void* GetStructListElement(void* out, unsigned int index);
};
}

class WorldDatabase {
public:
    class IdPool {
    public:
        void Save(Gff4::BlockRef* writer, unsigned int group);
    };

    void WriteToSave(void* saveRef);
private:
    char pad0[0x30];
public:
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D5AD0
void WorldDatabase::WriteToSave(void* saveRef)
{
    Gff4::BlockRef list;
    unsigned int local_24[3];
    unsigned int local_c[3];
    if (*(int*)saveRef != 0) {
        ((Gff4::BlockRef*)saveRef)->GetStructListField(&list, 0x4074);
        if (list.pad[0] != 0) {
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
