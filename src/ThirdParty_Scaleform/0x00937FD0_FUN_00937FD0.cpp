__forceinline void* operator new(unsigned, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct BufferData { char pad[16]; char* text; unsigned size; };
struct GASActionBuffer {
    int unk0, unk4, unk8;
    GASActionBuffer(void*, BufferData*);
};
typedef struct { void FUN_00967090(GASActionBuffer*, int); } Context;
struct GASDoAction { int unk0; BufferData* unk4; void FUN_00937FD0(void*, int); };
// Executes a nonempty action buffer through the supplied context.
// FUNCTION: 0x00937FD0
void GASDoAction::FUN_00937FD0(void* context, int arg) {
    if (unk4 && unk4->size >= 1 && *unk4->text) {
        GASActionBuffer* p = (GASActionBuffer*)GMemory::Alloc(0x28);
        if (p) {
            p->unk4 = 0x56471e89;
            p->unk8 = 0x9fe1234a;
            BufferData* data = unk4;
            void* root = ((void* (__thiscall *)(void*))(*(void***)context)[23])(context);
            p = new (p) GASActionBuffer((char*)root + 0x78, data);
        } else p = 0;
        ((Context*)context)->FUN_00967090(p, arg);
        if (p) ((void (__fastcall *)(GASActionBuffer*, int))((void**)(p->unk8))[1])(p, 0);
    }
}



