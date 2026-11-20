#include <windows.h>
namespace GMemory { void __stdcall Free(void* ptr); }
struct RCNode { int unk0; int unk4; volatile LONG refCount; };
struct RCPtr {
    RCNode* p;
    void Assign(const RCPtr& other);
};
struct Data { unsigned length; unsigned capacity; volatile long refs; char text[1]; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct Entry : RCPtr { float f; int i; };
struct Table { Entry* FUN_0090DF90(Object* key); };
struct Holder { int unk0, unk4, unk8, unk0C, unk10; Table* table; bool FUN_0090E180(Entry* out, const char* name); };

// Looks up a name in the table and copies the found entry to out.
// FUNCTION: 0x0090E180
bool Holder::FUN_0090E180(Entry* out, const char* name)
{
    if (!table)
        return false;
    Object s;
    s.FUN_0090F2A0(name);
    Entry* e = table->FUN_0090DF90(&s);
    Data* d = s.data;
    if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0)
        GMemory::Free(d);
    if (e) {
        out->Assign(*e);
        out->f = e->f;
        out->i = e->i;
        return true;
    }
    return false;
}
