// Candidate for 0x004D67E0 WorldDatabase::ReleaseObjectById.

namespace ECBase {
template<class K, class V>
class ECHashMap {
public:
    V* Find(K* key);
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    unsigned int erase(K* key);
};
}

class RefCounted {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void AddRef();                // slot 3 (+0x0c)
    virtual unsigned int GetRefCount();   // slot 4 (+0x10)
    virtual void Release(int unused);     // slot 5 (+0x14)
};

class WorldDatabase : public ECBase::ECHashMap<unsigned int, RefCounted*> {
public:
    void ReleaseObjectById(unsigned int id);
};

// FUNCTION: 0x004D67E0
void WorldDatabase::ReleaseObjectById(unsigned int id)
{
    if (id != 0xffffffff) {
        RefCounted* obj = *Find(&id);
        if (obj != 0) {
            if (obj->GetRefCount() > 1) {
                obj->AddRef();
                return;
            }
            reinterpret_cast<stdext::hash_map<unsigned int, RefCounted*>*>(this)->erase(&id);
            obj->Release(1);
        }
    }
}
