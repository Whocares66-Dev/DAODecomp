namespace DirtySDK { int SocketLookup(int, int); }
struct Data { int v[6]; };
struct Entry { Data data; int value; int lookup; };
struct Registry { int pad[2]; void* slots[16]; };
struct State { int pad; int unk4; Entry entries[4]; int count; Registry* registry; };
__forceinline int FindEntry(State* self) {
    int i = 0;
    Entry* entry = self->entries;
    do {
        if (!entry->data.v[0] && !entry->data.v[2]) return i;
        ++i;
        ++entry;
    } while (i < 4);
    return -1;
}
// Adds an entry and registers the containing object on its first entry.
// FUNCTION: 0x004281D0
int __fastcall FUN_004281D0(State* self, void*, int host, int value, const Data* data) {
    if (self->count < 4) {
        int i = FindEntry(self);
        self->entries[i].data = *data;
        self->entries[i].value = value;
        self->entries[i].lookup = DirtySDK::SocketLookup(host, 10000);
        ++self->count;
        if (self->count == 1) {
            void* ptr = &self->unk4;
            Registry* registry = self->registry;
            for (int k = 0; k < 16; ++k) {
                if (!registry->slots[k]) { registry->slots[k] = ptr; break; }
            }
        }
        return 0;
    }
    return -1;
}
