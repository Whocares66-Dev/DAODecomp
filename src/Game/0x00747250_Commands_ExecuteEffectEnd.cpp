// SyncAlign.h describes the creature data but omits this nonvirtual member.
// Supplement its declaration locally, without adding storage or a vtable slot.
#define unk7B0 unk7B0; void SetControllerInteractionCount(unsigned char count)
#include "SyncAlign.h"
#undef unk7B0

// Access to creature operations not yet exposed by the shared layout.
static __forceinline void EndManualPlacement(CCCreature* creature) {
    typedef void (__thiscall *EndPlacement)(CCCreature*);
    (*reinterpret_cast<EndPlacement**>(creature))[0x178 / 4](creature);
}

static __forceinline SyncAlign& GetSyncAlign(CCCreature* creature) {
    return *reinterpret_cast<SyncAlign*>(creature->pad744);
}

class ObjPart {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(int a);            // +0x4c
};

class Stub {
public:
    int* GetDword_0x0();
};

class CCObject {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual CCCreature* GetCreature();   // +0x10
    char pad0[0x6c];
    ObjPart part;                        // +0x70
    char pad1[0x158 - 0x74];
    Stub* stub158;                       // +0x158
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    void ExecuteEffectEnd(void* command, void* object);
};

// FUNCTION: 0x00747250
void Commands::ExecuteEffectEnd(void* command, void* object)
{
    CCObject* obj = (CCObject*)object;
    if (obj != 0) {
        if (command != 0 && ((int*)command)[1] != 0) {
            CCCreature* c = obj->GetCreature();
            if (c != 0) {
                c->SetControllerInteractionCount(1);
                EndManualPlacement(c);
                GetSyncAlign(c).ReverseIfPositive();
                GetSyncAlign(c).StopPartnerRate();
            }
        }
        if (obj->stub158 != 0) {
            int* p = obj->stub158->GetDword_0x0();
            if (p != 0 && p[9] == 8) {
                obj->part.vf13(0);
            }
        }
    }
    EndShared(command, object);
}
