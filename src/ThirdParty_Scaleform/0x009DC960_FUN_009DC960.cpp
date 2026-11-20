struct Item;
struct Context;
struct Source { virtual void f0(); virtual void f1(); virtual Item* f2(); };
struct Item { virtual void f0(); virtual bool f1(int, int, int, int, int, int); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(void*); };
struct Data { int unk0; Context* unk4; unsigned unk8; int unkC; };
struct Entry { Item* item; Data data; };
struct Context { int unk0, unk4; int pad8[13]; Entry entries[1]; };
// Creates and initializes an entry when it is absent.
// FUNCTION: 0x009DC960
bool __fastcall FUN_009DC960(Context* self, void*, Source* source, unsigned index) {
    Entry* entry = &self->entries[index];
    if (!entry->item) {
        entry->item = source->f2();
        if (!entry->item) return false;
        Data* data = &entry->data;
        data->unk4 = self;
        data->unk8 = index & 0xffff7fff;
        entry->item->f9(data);
        if (!entry->item->f1(self->unk0, self->unk4, 9, 0, 0, 0)) return false;
    }
    return true;
}

