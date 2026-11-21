#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class GLock {
public:
    void Lock();
    void Unlock();
    int pad0[5];
};

class GFxResource;
struct ResourceHandle {
    int kind;
    union {
        GFxResource* resource;
        unsigned index;
    };
    __forceinline ResourceHandle(unsigned i) : kind(1), index(i) {}
};

struct ResourceId {
    unsigned value;
};

struct EntryRef {
    const ResourceId* key;
    const ResourceHandle* value;
};

struct ResourceTable {
    void FUN_0091A010(const EntryRef&, unsigned);
};

class GFxMovieDataDef {
public:
    struct LoadTaskData {
        char pad0[0x70];
        int unk70;
        char pad74[0x4c];
        unsigned nextIndex;
        GLock lock;
        ResourceTable resources;
        ResourceHandle FUN_0091BC00(ResourceId key);
    };
};

__forceinline void insertResource(ResourceTable& table, const ResourceId& key, const ResourceHandle& handle)
{
    EntryRef pair;
    pair.key = &key;
    unsigned hash = (key.value >> 8) ^ key.value;
    _ReadWriteBarrier();
    pair.value = &handle;
    table.FUN_0091A010(pair, hash);
}

// Assigns the next binding index to a resource ID under the resource table's optional lock.
// FUNCTION: 0x0091BC00
ResourceHandle GFxMovieDataDef::LoadTaskData::FUN_0091BC00(ResourceId key)
{
    ResourceHandle handle(nextIndex);
    ++nextIndex;

    LoadTaskData* locked = 0;
    if (unk70 < 2) {
        locked = this;
        lock.Lock();
    }
    insertResource(resources, key, handle);
    if (locked)
        locked->lock.Unlock();
    return handle;
}

