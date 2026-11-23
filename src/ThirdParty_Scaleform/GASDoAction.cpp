#include "../../include/GASDoAction.h"

// From src/ThirdParty_Scaleform/0x00933300_FUN_00933300.cpp
// FUNCTION: 0x00933300 GASDoAction::`scalar deleting destructor'
GASDoAction* Make()
{
    return new GASDoAction;
}

// From src/ThirdParty_Scaleform/0x00937F50_FUN_00937F50.cpp
// FUNCTION: 0x00937F50
void GASDoAction::NoOp_4(void* p) {
    GAS* gas = (GAS*)p;
    if (unk4 && unk4->size >= 1 && *unk4->text) {
        GASActionBuffer* p = (GASActionBuffer*)GMemory::Alloc(0x28);
        if (p) {
            p->unk4 = 0x56471e89;
            p->unk8 = 0x9fe1234a;
            ActionData* data = unk4;
            char* ctx = gas->f5c();
            p = new (p) GASActionBuffer((GASStringContext*)(ctx + 0x78), (GASActionBufferData*)data);
        } else p = 0;
        gas->FUN_00967090(p, 4);
        if (p) ((RefVtable*)p->unk8)->release(p, 0);
    }
}

// From src/ThirdParty_Scaleform/0x00937FD0_FUN_00937FD0.cpp
// FUNCTION: 0x00937FD0
void GASDoAction::vf08(void* context, int arg) {
    if (unk4 && unk4->size >= 1 && *unk4->text) {
        GASActionBuffer* p = (GASActionBuffer*)GMemory::Alloc(0x28);
        if (p) {
            p->unk4 = 0x56471e89;
            p->unk8 = 0x9fe1234a;
            BufferData* data = unk4;
            void* root = ((void* (__thiscall *)(void*))(*(void***)context)[23])(context);
            p = new (p) GASActionBuffer((GASStringContext*)((char*)root + 0x78), (GASActionBufferData*)data);
        } else p = 0;
        ((Context*)context)->FUN_00967090(p, arg);
        if (p) ((void (__fastcall *)(GASActionBuffer*, int))((void**)(p->unk8))[1])(p, 0);
    }
}

// From src/ThirdParty_Scaleform/0x009380D0_FUN_009380D0.cpp
// FUNCTION: 0x009380D0
void __stdcall GASDoAction::FUN_009380D0(Loader* loader, int* tag) {
 FUN_009105E0(&loader->unk1C, "tag %d: DoActionLoader\n", *tag);
 FUN_00933CF0(&loader->unk1C, "-- actions in frame %d\n", loader->unk28->unk74);
 FUN_00917220* a = &loader->unk28->allocator;
 void* mem;
 if (a->remaining >= 8) { mem = a->current; a->current += 8; a->remaining -= 8; } else mem = FUN_00917640(a, a->remaining, 8);
 GASDoAction* action = mem ? new(mem) GASDoAction : 0;
 void* p = loader->unk310;
 if (!p) p = (char*)loader + 0x30;
 action->FUN_00937ED0(p);
 GArrayDataBase<GASDoAction*>* array = &loader->unk2EC[loader->unk2E4];
 unsigned n = array->size + 1;
 array->Resize(n);
 array->data[n-1] = action;
}
