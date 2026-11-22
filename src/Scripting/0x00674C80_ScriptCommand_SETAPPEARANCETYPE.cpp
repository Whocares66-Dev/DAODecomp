#include <windows.h>
#include "ResourceHandle.h"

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

class EffectsHolder {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual CAnimation* GetAnimation();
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
    EffectsHolder sub70;
    char pad1[0x7b0 - 0x74];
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
        if (creature->sub70.GetAnimation()) {
            unsigned char flags = creature->sub70.GetAnimation()->flags;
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
