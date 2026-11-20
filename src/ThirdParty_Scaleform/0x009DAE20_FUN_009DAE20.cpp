typedef struct {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual bool f5();
} EntryObject;
typedef struct { unsigned flags; EntryObject* object; } Entry;
typedef struct { Entry* entries; unsigned count; } Container;
// Marks entries whose object is absent or accepts the virtual query.
// FUNCTION: 0x009DAE20
void __fastcall FUN_009DAE20(Container* self) {
    unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i) {
        EntryObject* obj = self->entries[i].object;
        if (!obj || obj->f5()) {
            Entry* entry = &self->entries[i];
            entry->flags |= 2;
        }
    }
}



