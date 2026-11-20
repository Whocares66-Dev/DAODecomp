namespace ECBase {
template<class K, class V> class ECHashMap {
public:
    __declspec(noinline) V* Find(K* key) { V* p = table[*key & mask]; *p = 0; return p; }
    V** table;
    unsigned int mask;
};
}

class WorldDatabase : public ECBase::ECHashMap<unsigned int, void*> {
public:
    class IdPool {
    public:
        unsigned int first;
        unsigned int last;
        unsigned int lastGiven;
        bool wrapped;
    };

    bool TakeId(unsigned int id, int group);
private:
    char pad0[0x28];
public:
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D5E60
bool WorldDatabase::TakeId(unsigned int id, int group)
{
    bool result = false;
    IdPool* pool = (&idPoolGroup0)[group];
    if (pool != 0) {
        if (id > pool->lastGiven && pool->wrapped == result) {
            pool->lastGiven = id;
            result = true;
        } else if (*Find(&id) == 0) {
            if (id > pool->lastGiven) {
                pool->lastGiven = id;
            }
            result = true;
        }
    }
    return result;
}
