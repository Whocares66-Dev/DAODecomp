class WorldDatabase;

namespace ECBase {
template<class K, class V> class ECHashMap {
public:
    void* Find(void* key);
};
}

class WorldDatabase : public ECBase::ECHashMap<unsigned int, int> {
public:
    class IdPool {
    public:
        unsigned int first;
        unsigned int last;
        unsigned int lastGiven;
        unsigned char wrapped;
    };

    int TakeNextId(int poolIndex);

private:
    char pad0[0x30];
public:
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D5DC0
int WorldDatabase::TakeNextId(int poolIndex)
{
    int result = -1;
    IdPool* pool = (&idPoolGroup0)[poolIndex];
    if (pool != 0) {
        pool->lastGiven = pool->lastGiven + 1;
        if (pool->lastGiven >= pool->last) {
            pool->wrapped = 1;
            pool->lastGiven = pool->first - 1;
        }
        if (pool->wrapped == 0) {
            result = pool->lastGiven;
        } else {
        unsigned int start = pool->lastGiven;
        unsigned int cur = pool->lastGiven;
        poolIndex = cur;
        int found = *(int*)Find(&poolIndex);
        while (found != 0) {
            poolIndex = cur = cur + 1;
            if (cur >= 0xffffffff) {
                poolIndex = cur = pool->first - 1;
            }
            if (cur == start) {
                return -1;
            }
            pool->lastGiven = cur;
            found = *(int*)Find(&poolIndex);
        }
        return cur;
        }
    }
    return result;
}





