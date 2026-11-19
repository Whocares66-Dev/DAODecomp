namespace ECBase {
template<class K, class V> class ECHashMap {
public:
    V* Find(K* key);
};
}

class WorldDatabase : public ECBase::ECHashMap<unsigned int, void*> {
public:
    bool AddObjectRef(void* object, int unused);
    bool AddObjectRefAlt(void* object, int unused);
    void* FindObject(unsigned int id, bool take);
private:
    char pad0[0xc];
    unsigned int objectCount;
};

// FUNCTION: 0x004D5EB0
void* WorldDatabase::FindObject(unsigned int id, bool take)
{
    if (id == 0xffffffff) {
        return 0;
    }
    void* object = *Find(&id);
    if (object != 0) {
        bool ok;
        if (take) {
            ok = AddObjectRef(object, 0);
        } else {
            ok = AddObjectRefAlt(object, 0);
        }
        if (!ok) {
            object = 0;
        }
    }
    return object;
}
