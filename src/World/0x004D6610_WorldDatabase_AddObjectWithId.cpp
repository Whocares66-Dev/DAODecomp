class WorldDatabase;

class IdProxy {
public:
    virtual void unk0();
    virtual void unk4(unsigned int id);
};

struct WorldDatabasePair {
    unsigned int key;
    void* value;
};

namespace stdext {
template<class K, class V> class hash_map {
public:
    void insert(int* iter, WorldDatabasePair* pair);
};
}

class WorldDatabase : public stdext::hash_map<unsigned int, int> {
public:
    class IdPool {
    public:
        unsigned int first;
        unsigned int last;
        unsigned int lastGiven;
        unsigned char wrapped;
    };

    int TakeNextId(int poolIndex);
    bool TakeId(unsigned int id, int poolIndex);

    int AddObjectWithId(void* proxy, int askedId);

private:
    char pad0[0x30];
public:
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D6610
int WorldDatabase::AddObjectWithId(void* proxy, int askedId)
{
    int result = -1;
    if (proxy != 0) {
        int poolIndex = 0;
        int id;
        if (askedId != -1) {
            id = askedId;
            poolIndex = 1;
            if ((unsigned int)askedId < idPoolGroup0->first || (unsigned int)askedId > idPoolGroup0->last) {
                if ((unsigned int)askedId >= idPoolGroup2->first && (unsigned int)askedId <= idPoolGroup2->last) {
                    poolIndex = 2;
                }
            } else {
                poolIndex = 0;
            }
            if (!TakeId(askedId, poolIndex)) {
                id = TakeNextId(poolIndex);
            }
        } else {
            id = TakeNextId(0);
        }
        ((IdProxy*)proxy)->unk4(id);
        WorldDatabasePair pair;
        int iter[3];
        pair.key = id;
        pair.value = proxy;
        insert(iter, &pair);
        result = id;
    }
    return result;
}
