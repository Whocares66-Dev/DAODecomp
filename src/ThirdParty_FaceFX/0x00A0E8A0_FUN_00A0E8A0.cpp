namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct Entry { virtual void unk00(); virtual void unk04(); int unk04data; int unk08; };
struct Buffer { Entry** data; unsigned capacity; unsigned size; };
struct Array { int pad[3]; Buffer buffer; };
struct Object { int pad[10]; Array* unk28; };
// Clears the entries and releases their pointer array.
// FUNCTION: 0x00A0E8A0
void __fastcall FUN_00A0E8A0(Object* self, void*, bool destroy)
{
    unsigned count = self->unk28->buffer.size;
    for (unsigned i = 0; i < count; ++i) {
        Entry* entry = self->unk28->buffer.data[i];
        if (destroy) entry->unk04();
        entry->unk04data = 0;
        entry->unk08 = 0;
    }
    Array* a = self->unk28;
    Buffer* b = &a->buffer;
    Entry** data = b->data;
    *(Entry** volatile*)&b->data = 0;
    unsigned capacity = *(volatile unsigned*)&b->capacity;
    b->capacity = 0;
    b->size = 0;
    OC3Ent::Face::FxFree(data, capacity * 4);
}


