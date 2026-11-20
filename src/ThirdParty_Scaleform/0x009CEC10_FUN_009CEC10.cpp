namespace GMemory { void* __stdcall Alloc(unsigned int); void __stdcall Free(void*); }
struct Entry { unsigned char value; char pad[3]; int data; };
struct Context { char pad[0x12]; unsigned short count; Entry* entries; };
// Resizes the entry array, preserving entries up to the smaller count.
// FUNCTION: 0x009CEC10
bool __fastcall FUN_009CEC10(Context* self, void*, unsigned short count) {
    if (count == self->count) return true;
    Entry* entries = 0;
    if (count) {
        entries = (Entry*)GMemory::Alloc(count * 8);
        if (!entries) return false;
    }
    if (self->entries) {
        unsigned short n = count < self->count ? count : self->count;
        for (unsigned i = 0; i < n; ++i) {
            Entry* old = &self->entries[i];
            entries[i].value = old->value;
            entries[i].data = old->data;
        }
        GMemory::Free(self->entries);
    }
    self->entries = entries;
    self->count = count;
    return true;
}

