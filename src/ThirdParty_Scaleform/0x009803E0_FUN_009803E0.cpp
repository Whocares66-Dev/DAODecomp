extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct GASStringManager;

struct GASStringNode {
    const char* data;
    GASStringManager* manager;
    GASStringNode* next;
    int refs;
    unsigned hash;
    unsigned size;
};

struct Entry {
    int next;
    GASStringNode* value;
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

union StringView {
    unsigned __int64 bits;
    struct {
        const char* data;
        unsigned size;
    };
};

struct CompareData {
    const char* data;
    unsigned hash;
    unsigned size;
};

unsigned FUN_0097FCD0(const char* data, unsigned size);

struct GASStringManager {
    Table* table;
    GASStringNode* head;
    char pad08[12];
    GASStringNode sentinel;

    int FUN_0097FED0(const CompareData* key, unsigned bucket);
    void FUN_0097FD70();
    const char* FUN_0097FE70(const char* data, unsigned size);
    void FUN_00980080(GASStringNode* const& entry, unsigned hash);
    void FUN_0097FF40(GASStringNode* entry);
    GASStringNode* FUN_009803E0(StringView text);
};

// Interns the supplied bytes, allocating a string node on a cache miss.
// FUNCTION: 0x009803E0
GASStringNode* GASStringManager::FUN_009803E0(StringView text)
{
    unsigned size = static_cast<unsigned>(text.bits >> 32);
    CompareData key;
    key.data = text.data;
    unsigned hash = FUN_0097FCD0(key.data, size);
    key.hash = hash;
    key.size = size;
    if (table) {
        unsigned bucket = table->mask & hash;
        int index = FUN_0097FED0(&key, bucket);
        if (index >= 0)
            return table->entries[index].value;
    }

    if (!head)
        FUN_0097FD70();
    GASStringNode* entry = head;
    if (entry)
        head = entry->next;
    GASStringNode*& slot = reinterpret_cast<GASStringNode*&>(text.size);
    slot = entry;
    if (entry) {
        entry->data = FUN_0097FE70(text.data, size);
        _ReadWriteBarrier();
        if (entry->data) {
            entry->refs = 0;
            entry->size = size;
            entry->hash = hash;
            entry->next = 0;
            _ReadWriteBarrier();
            FUN_00980080(slot, entry->hash);
            return entry;
        }
        FUN_0097FF40(entry);
    }
    return &sentinel;
}
