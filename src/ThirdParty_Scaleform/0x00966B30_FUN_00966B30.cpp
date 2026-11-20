namespace GMemory { void* __stdcall Alloc(unsigned int); }
inline void* operator new(unsigned int, void* p) { return p; }
struct GFxDrawingContext;
struct GRefCountVTable { void* unk0; void (__fastcall *Release)(GFxDrawingContext*, int); };
struct GFxDrawingContext {
    int unk0;
    int unk4;
    union { unsigned int unk8; GRefCountVTable* releaseTable; };
    GFxDrawingContext() throw();
    bool FUN_009DBC80(bool);
};
struct GFxSprite {
    int pad0[0x1b4 / 4];
    GFxDrawingContext* unk1B4;
    void FUN_00966B30(bool);
    void FUN_00964E90();
    void FUN_0097B310();
};
void GFxSprite::FUN_00964E90() { *((unsigned char*)*(void**)((char*)this + 0x9c) + 0x9ca) = 1; }
void GFxSprite::FUN_0097B310() { *((unsigned char*)this + 0x6a) &= 0xf3; }
// Creates the drawing context if needed and forwards the argument to it.
// FUNCTION: 0x00966B30
void GFxSprite::FUN_00966B30(bool arg) {
    if (!unk1B4) {
        GFxDrawingContext* mem = (GFxDrawingContext*)GMemory::Alloc(0x90);
        GFxDrawingContext* p;
        if (mem) {
            mem->unk4 = 0x56471e89;
            mem->unk8 = 0x9fe1234a;
            p = new (mem) GFxDrawingContext;
        } else p = 0;
        if (unk1B4) unk1B4->releaseTable->Release(unk1B4, 0);
        unk1B4 = p;
    }
    FUN_00964E90();
    FUN_0097B310();
    GFxDrawingContext* __restrict context = unk1B4;
    context->FUN_009DBC80(arg);
}


