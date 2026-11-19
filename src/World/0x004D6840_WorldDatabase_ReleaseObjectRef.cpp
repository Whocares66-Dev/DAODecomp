namespace stdext {
template <class K, class V>
struct hash_map {
    unsigned int erase(unsigned int* key);
};
}

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void Release();
    virtual unsigned int GetRefCount();
    virtual void Delete(int flags);
    virtual unsigned int GetId();
};

class WorldDatabase : public stdext::hash_map<unsigned int, int> {
public:
    WorldDatabase();
    static void* CreateInstance();
    void ReleaseObjectRef(GameObject** slot);
private:
    char pad0[0x3c];
};

// FUNCTION: 0x004D6840
void WorldDatabase::ReleaseObjectRef(GameObject** slot)
{
    if (*slot != 0) {
        unsigned int count = (*slot)->GetRefCount();
        if (count > 1) {
            (*slot)->Release();
            return;
        }
        unsigned int id = (*slot)->GetId();
        this->erase(&id);
        if (*slot != 0) {
            (*slot)->Delete(1);
        }
        *slot = 0;
    }
}
