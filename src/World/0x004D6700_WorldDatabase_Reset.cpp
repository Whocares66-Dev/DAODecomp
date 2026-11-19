namespace ECMemory {
void operator_delete(void* p);
}

class WorldDatabase {
public:
    class IdPool {
    public:
        unsigned int first;
        unsigned int last;
        unsigned int lastGiven;
        unsigned char wrapped;
    };

    void DeleteAllObjects();
    void CreateIdPools();
    void Reset(bool recreatePools);
private:
    char pad0[0x30];
public:
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D6700
void WorldDatabase::Reset(bool recreatePools)
{
    DeleteAllObjects();
    if (idPoolGroup0 != 0) {
        ECMemory::operator_delete(idPoolGroup0);
        idPoolGroup0 = 0;
    }
    if (idPoolGroup1 != 0) {
        ECMemory::operator_delete(idPoolGroup1);
        idPoolGroup1 = 0;
    }
    if (idPoolGroup2 != 0) {
        ECMemory::operator_delete(idPoolGroup2);
        idPoolGroup2 = 0;
    }
    if (recreatePools) {
        CreateIdPools();
    }
}
