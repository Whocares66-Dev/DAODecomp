#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct GASActionBuffer;
struct ActionData { char pad[0x10]; char* text; unsigned size; };
struct GASActionBuffer {
    int unk0, unk4, unk8;
    GASActionBuffer(void*, ActionData*) throw();
};
struct GASDoAction {
    void* unk0; ActionData* unk4;
    void FUN_00937F50(class GAS*);
};
struct GAS {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual char* f5c();
    void FUN_00967090(GASActionBuffer*, int);
};
struct RefVtable { void* unk0; void (__fastcall *release)(GASActionBuffer*, int); };
// Queues an action buffer when the action text is nonempty.
// FUNCTION: 0x00937F50
void GASDoAction::FUN_00937F50(GAS* gas) {
    if (unk4 && unk4->size >= 1 && *unk4->text) {
        GASActionBuffer* p = (GASActionBuffer*)GMemory::Alloc(0x28);
        if (p) {
            p->unk4 = 0x56471e89;
            p->unk8 = 0x9fe1234a;
            ActionData* data = unk4;
            char* ctx = gas->f5c();
            p = new (p) GASActionBuffer(ctx + 0x78, data);
        } else p = 0;
        gas->FUN_00967090(p, 4);
        if (p) ((RefVtable*)p->unk8)->release(p, 0);
    }
}


