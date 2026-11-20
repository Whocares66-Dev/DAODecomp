struct GFxRefVt {
    void* slot0;
    void(__fastcall* Release)(struct GFxStream* s, int flag);
};

struct GFxStream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int Write(const void* buf, int size);
    int unk4;
    GFxRefVt* refVt;
};

struct GFxWriteBuf {
    int unk0;
    int used;
    int unk8;
    int unkC;
    int unk10;
    GFxStream* stream;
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
        if (b->stream->Write(b->data, n) != n)
            return;
    }
    GFxStream* s = b->stream;
    if (s)
        s->refVt->Release(s, 0);
    GMemory::Free(b);
    w->buf = 0;
}
