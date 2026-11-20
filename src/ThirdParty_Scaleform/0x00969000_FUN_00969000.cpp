namespace GMemory { void* __stdcall Alloc(unsigned int); }
inline void* operator new(unsigned int, void* p) { return p; }
struct GFxDrawingContext;
struct GRefCountVTable { void* unk0; void (__fastcall *Release)(GFxDrawingContext*, int); };
struct GFxDrawingContext {
    int unk0; int unk4;
    union { unsigned int unk8; GRefCountVTable* releaseTable; };
    GFxDrawingContext() throw();
};
bool __fastcall FUN_009DB930(GFxDrawingContext*);
void __fastcall FUN_009DB760(void*);
struct GFxSprite {
    int pad0[0x1b4 / 4];
    GFxDrawingContext* unk1B4;
    void FUN_00966B30(bool);
    void FUN_00969000();
};
// Creates a drawing context if needed and resets it when inactive.
// FUNCTION: 0x00969000
void GFxSprite::FUN_00969000() {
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
    if (!FUN_009DB930(unk1B4)) {
        FUN_00966B30(false);
        FUN_009DB760(unk1B4);
    }
}
