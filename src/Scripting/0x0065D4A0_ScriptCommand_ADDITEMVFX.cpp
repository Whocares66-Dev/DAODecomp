// Supplement nonvirtual declarations absent from the verified header.
#define SetCreator(id) SetCreator(id); static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId)
#define WriteToSave(arg) WriteToSave(arg); void AddEffect(CGameEffect* effect)
#include "SEffectsHolder.h"
#undef WriteToSave
#undef SetCreator

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class GameObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* GetCreature();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ADDITEMVFX(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065D4A0
int ScriptCommand::ADDITEMVFX(int, int)
{
    unsigned int objectId;
    int duration;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&duration) == 0) {
        return -639;
    }
    CGameEffect* effect = new CGameEffect(4);
    if (effect != 0) {
        effect->durationType = 3;
        effect->SetInteger(0, duration);
        CGameEffect::SetCreatorFromObjectId(effect, objectId);
        GameObject* obj = (GameObject*)g_clientExoApp->GetObjectById(objectId);
        if (obj != 0) {
            void* creature = obj->GetCreature();
            if (creature != 0) {
                if (*(int*)((char*)creature + 0x4a8) != -1) {
                    ((SEffectsHolder*)((char*)obj + 0x70))->AddEffect(effect);
                } else {
                    EffectList* list = *(EffectList**)((char*)creature + 0x158);
                    list->AddEffect(effect);
                }
                return 0;
            }
        }
        // The verified header omits the runtime virtual deleting destructor.
        typedef void (__thiscall *DeletingDestructor)(CGameEffect*, unsigned int);
        ((DeletingDestructor)(*(void***)effect)[0])(effect, 1);
    }
    return 0;
}
