// Candidate for 0x00924890 FUN_00924890.
struct Impl;
typedef void (__fastcall *ReleaseFn)(struct Obj* self, int arg);
struct Vt { int unk0; ReleaseFn release; };
struct Obj { int unk0; int unk4; Vt* vt; };
struct Node { int unk0; int unk4; int unk8; int refCount; void FUN_009802B0(); __forceinline void Release() { if (--refCount == 0) FUN_009802B0(); } };
struct Entry { int key; Node* node; int unk8; Obj* obj; };
struct Table { int unk0; int count; Entry entries[1]; };

void __stdcall Free(void* ptr);

struct Holder { Table* table; };

// Destroys every live entry of the table (releases its object and node refcount), then frees the table.
// FUNCTION: 0x00924890
void __fastcall FUN_00924890(Holder* h)
{
    if (h->table != 0) {
        unsigned n = h->table->count;
        for (unsigned i = 0; i <= n; i++) {
            Entry* e = &h->table->entries[i];
            if (e->key != -2) {
                if (e->obj != 0)
                    e->obj->vt->release(e->obj, 0);
                e->node->Release();
                e->key = -2;
            }
        }
        Free(h->table);
        h->table = 0;
    }
}
