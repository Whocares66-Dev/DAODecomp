#include <windows.h>

struct RefObject {
    virtual ~RefObject();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28(void*);
    long refs;
};
struct Entry { RefObject* object; int unk04[3]; int unk10; };
struct FUN_009DD890_Context {
    int unk00[2];
    unsigned count;
    int unk0C[12];
    Entry entries[1];
    void FUN_009DD890();
};
// Clears each entry and releases its referenced object.
// FUNCTION: 0x009DD890
void FUN_009DD890_Context::FUN_009DD890() {
    for (unsigned i = 0; i < count; ++i) {
        Entry* entry = &entries[i];
        if (entry->object) {
            entry->object->unk28(&entry->unk04);
            RefObject* object = entry->object;
            if (InterlockedExchangeAdd(&object->refs, -1) - 1 == 0 && object)
                delete object;
            entry->object = 0;
        }
        entry->unk10 = 0;
    }
}
