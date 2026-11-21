struct Entry {
    const char* key;
    void* owner;
    union {
        Entry* nextFree;
        Entry* volatile related;
    };
    int refCount;
    volatile unsigned flags;
    int length;
};
struct CompareData {
    const char* key;
    unsigned hash;
    int length;
    CompareData(const char*);
};
unsigned FUN_0097FCD0(const char*, int);
__forceinline CompareData::CompareData(const char* k) : key(k) {}
struct CompareRecord { int pad[4]; unsigned hash; };
bool FUN_0097FEA0(const CompareRecord*, const CompareData*);
// Searches a chained hash bucket for a matching record.
unsigned __fastcall FUN_0097FED0(unsigned** self, void*, const CompareData* key, unsigned bucket)
{
    unsigned* table = *self;
    unsigned* entry = table + 2 + bucket * 2;
    unsigned index = bucket;
    if (*entry != (unsigned)-2 && (((CompareRecord*)entry[1])->hash & table[1]) == bucket) {
        for (;;) {
            if ((((CompareRecord*)entry[1])->hash & table[1]) == bucket && FUN_0097FEA0((CompareRecord*)entry[1], key))
                return index;
            index = *entry;
            if (index == (unsigned)-1) break;
            table = *self;
            entry = table + 2 + index * 2;
        }
    }
    return (unsigned)-1;
}
void FUN_0097FD70();
void FUN_00980080();
__forceinline Entry* Allocate(unsigned** self) {
    if (!self[1]) ((void (__thiscall *)(unsigned**))FUN_0097FD70)(self);
    Entry* e = (Entry*)self[1];
    if (e) self[1] = (unsigned*)e->nextFree;
    return e;
}
// Interns a borrowed string and merges the supplied flags into an existing entry.
// FUNCTION: 0x00980310
Entry* __fastcall FUN_00980310(unsigned** self, void*, const char* key, int length, unsigned flags) {
    CompareData data(key);
    unsigned hash = data.hash = FUN_0097FCD0(key, length);
    data.length = length;
    if (self[0]) {
        const CompareData* keyData = &data;
        unsigned bucket = hash & self[0][1];
        int index = ((int (__thiscall *)(unsigned**, const CompareData*, unsigned))FUN_0097FED0)(self, keyData, bucket);
        if (index >= 0) {
            Entry* entry = *(Entry**)((char*)self[0] + 12 + index * 8);
            entry->flags |= flags;
            return entry;
        }
    }
    Entry* entry = Allocate(self);
    Entry* result = entry;
    if (result) {
        result->refCount = 0;
        result->length = length;
        result->key = key;
        result->flags = hash | flags | 0x40000000;
        result->related = 0;
        ((void (__thiscall *)(unsigned**, Entry**, unsigned))FUN_00980080)(self, &entry, result->flags);
        return result;
    }
    return (Entry*)((char*)self + 0x14);
}
