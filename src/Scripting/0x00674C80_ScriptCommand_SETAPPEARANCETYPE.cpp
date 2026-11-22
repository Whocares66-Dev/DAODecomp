#include "ResourceHandle.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
    void* target; unsigned char weak;
};
}

class CAnimation {
public:
    char pad0[0x10];
    unsigned char flags;
};

class CAppearance {
public:
    unsigned short GetAppearanceType() const { return appearanceType; }
    unsigned short GetOriginalType() const { return originalAppearanceType; }
    CAppearance();
    virtual ~CAppearance();
    void CopyFrom(CAppearance* src);
    void SetOriginalType(unsigned short type);
    void SizeFromAprBase(unsigned short type);
    unsigned int GetModelKind(unsigned char original);
    char pad0[0x54];
    unsigned short appearanceType;
    unsigned short originalAppearanceType;
    char pad1[0x1e4 - 0x5c];
    ResourceHandle morphRef;
    char pad2[4];
};

class CCCreature {
public:
    char pad0[0x70];
    unsigned char sub70[sizeof(SEffectsHolder)];
    char pad1[0x7b0 - 0x70 - sizeof(SEffectsHolder)];
    CAppearance* appearance;
    bool modelBuildAllowed;
    CAppearance* GetAppearance() const { return appearance; }
    void SetAppearance(int a, int b, int c, int d);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

void* operator_new(unsigned int size);

class ScriptCommand {
public:
    int SETAPPEARANCETYPE(int, int);
};

// FUNCTION: 0x00674C80
int ScriptCommand::SETAPPEARANCETYPE(int, int argc)
{
    int none = -1;
    int zero = 0;
    int objectId = none;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    CAppearance* newApp = 0;
    int type = zero;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    int subType; subType = 0;
    if (argc >= 3 && g_pVirtualMachine->StackPopInteger(&subType) == 0)
        return -639;
    if (type != none && type <= zero)
        return 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature == 0)
        return 0;
    CAppearance* app = creature->appearance;
    if (app == 0)
        return 0;
    if (subType != zero && type > zero)
        app->SetOriginalType((unsigned short)type);
    if ((unsigned short)type != app->GetAppearanceType()) {
        newApp = new CAppearance();
        newApp->CopyFrom(app);
        if (type == none) {
            newApp->SizeFromAprBase(app->GetOriginalType());
        } else {
            newApp->SizeFromAprBase((unsigned short)type);
            Multithreading::SynchSafePointer<int> ref(0);
            newApp->morphRef = *(ResourceHandle*)&ref;
        }
        if (((SEffectsHolder*)creature->sub70)->GetAnimation()) {
            unsigned char flags = ((CAnimation*)((SEffectsHolder*)creature->sub70)->GetAnimation())->flags;
            if (!(flags & (unsigned char)newApp->GetModelKind(0)))
                goto cleanup;
        }
        {
            if (creature->modelBuildAllowed) {
                creature->SetAppearance((int)newApp, 0, 0, 0);
            } else {
                creature->appearance->SizeFromAprBase(newApp->GetAppearanceType());
                Multithreading::SynchSafePointer<int> ref2(0);
                creature->GetAppearance()->morphRef = *(ResourceHandle*)&ref2;
            }
        }
cleanup:
        if (newApp != 0)
            delete newApp;
    }
    return 0;
}
