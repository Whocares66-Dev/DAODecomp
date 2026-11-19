namespace std {
template<class K, class V> struct map {
    int pad[3];
    V* find_or_default(const K* key);
    void FUN_004E07B0(unsigned int value);
};
}

class Core {
public:
    int pad0[2];
    int unk8;
    int unkC;
    unsigned int GetDword_0x8();
    template<class T> void ListRemoveValue(T* value);
};

class TwoDimArrayCache_Entry {
public:
    virtual void Destroy(int flags);
    int pad4;
    unsigned int refCount;
};

class TwoDimArrayCache {
public:
    int unk0;
    unsigned int entryLimit;
    Core entryList;
    std::map<unsigned int, TwoDimArrayCache_Entry*> entryMap;
    void ReleaseReference(unsigned int key);
};

// FUNCTION: 0x004E1210
void TwoDimArrayCache::ReleaseReference(unsigned int key)
{
    TwoDimArrayCache_Entry* e = *entryMap.find_or_default(&key);
    key = (unsigned int)e;
    if (e != 0 && e->refCount > 0 && --(*(volatile unsigned int*)&e->refCount) == 0) {
        if (entryList.GetDword_0x8() > entryLimit) {
            entryList.ListRemoveValue(&key);
            entryMap.FUN_004E07B0((unsigned int)&e->pad4);
            e->Destroy(1);
        }
    }
}
