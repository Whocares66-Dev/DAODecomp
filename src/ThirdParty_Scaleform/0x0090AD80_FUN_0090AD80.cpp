#include "GFxStream.h"  // verified class header (tools/adopt.py)
#include "GFile.h"  // verified class header (tools/adopt.py)
struct GFileRefVt {
    void* slot0;
    void(__fastcall* Release)(struct GFile* s, int flag);
};


struct GFxWriteBuf {
    int unk0;
    int used;
    int unk8;
    int unkC;
    int unk10;
    GFile* stream;
    char data[0x1000];
};

struct GFxWriter {
    char pad[0x18];
    GFxWriteBuf* buf;
};

namespace GMemory { void __stdcall Free(void* ptr); }

// Flushes the pending write buffer to the stream, then releases the stream and frees the buffer.
// FUNCTION: 0x0090AD80
void FUN_0090AD80(GFxWriter* w)
{
    GFxWriteBuf* b = w->buf;
    int n = 0x1000 - b->used;
    if (n > 0) {
        if (reinterpret_cast<int (__thiscall **)(GFile*, const void*, int)>(*reinterpret_cast<void***>(b->stream))[9](b->stream, b->data, n) != n)
            return;
    }
    GFile* s = b->stream;
    if (s)
        reinterpret_cast<GFileRefVt*>(s->unk8)->Release(s, 0);
    GMemory::Free(b);
    w->buf = 0;
}


