#include "CGameObject.h"

namespace std {
struct wstring {
    unsigned int unk0[5];
    unsigned int length;
    unsigned int capacity;
};

template<class T> struct vector {
    explicit vector(unsigned int count);
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    explicit ECDynArray(unsigned int count);
    int FindOrAppend(T* value);
};
}

namespace stdext {
template<class K, class V> struct hash_map {
    bool count(const K& key) const;
    int unk0[10];
};
}

template<class T> struct StringMap {
    stdext::hash_map<std::wstring, T> map;
    std::wstring name;
    T defaultValue;
    unsigned char Insert(const std::wstring& key, const T& value);
    T* FindOrDefault(const std::wstring& key);
};

typedef ECBase::ECDynArray<unsigned int> ObjectIds;

class CCArea : public CGameObject {
public:
    char pad18[0x1d0 - sizeof(CGameObject)];
    StringMap<ObjectIds*> creaturePool;
    void AddPooledObject(const std::wstring& templateName, unsigned int id);
};

static __forceinline ObjectIds* AllocatePool() {
    return new ObjectIds(0);
}

static __forceinline void InsertPool(StringMap<ObjectIds*>& pool, const std::wstring& key, ObjectIds* ids) {
    pool.Insert(key, ids);
}

// FUNCTION: 0x00687360
void CCArea::AddPooledObject(const std::wstring& templateName, unsigned int id)
{
    if (templateName.length != 0) {
        if (!creaturePool.map.count(templateName)) {
            InsertPool(creaturePool, templateName, AllocatePool());
        }
        ObjectIds* ids = *creaturePool.FindOrDefault(templateName);
        if (ids != 0)
            ids->FindOrAppend(&id);
    }
}
