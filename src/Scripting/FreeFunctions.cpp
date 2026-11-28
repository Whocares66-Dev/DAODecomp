#include "SmartData/Attribute.h"
#include "CVirtualMachine.h"

// From src/Scripting/0x00655170_ScriptBackend_SetFacing.cpp
class Vector3;
class MovementController;

class CCSubObject
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual bool IsActive();
};

class CCObject
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void *ReturnZero_10();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void SetFacingAngle(float angle);
    int pad0[0x70 / 4 - 1];
    CCSubObject sub;
    void SetOrientation(const void *v);
};

class Vector3
{
  public:
    static float __cdecl ToAngle(Vector3 *v);
};

class MovementController
{
  public:
    void SetDesiredFacing(Vector3 *v);
};

// FUNCTION: 0x00655170
void __cdecl SetFacing(CCObject *param_1, Vector3 *param_2)
{
    if (!param_1->sub.IsActive())
    {
        param_1->SetOrientation(param_2);
        return;
    }
    void *pvVar3 = param_1->ReturnZero_10();
    if (pvVar3 != 0)
    {
        ((MovementController *)((char *)pvVar3 + 0xa30))->SetDesiredFacing(param_2);
        return;
    }
    int *vt = *(int **)param_1;
    ((void(__thiscall *)(CCObject *, float))vt[30])(param_1, Vector3::ToAngle(param_2));
}

// From src/Scripting/0x0066CF60_ScriptBackend_GetCreatureProperty.cpp
class CreatureProperties
{
  public:
    float GetTotal(unsigned int id);
    float GetBase(unsigned int id);
    float GetCurrent(unsigned int id);
    float GetModifier(unsigned int id);
};

class CreatureData
{
  public:
    char pad0[0x190];
    CreatureProperties props;
};

class Creature
{
  public:
    char pad0[0x7c4];
    SmartData::Attribute<CreatureData *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr;
};

class CClientExoApp
{
  public:
    Creature *GetCreatureById(unsigned int id);
};
extern CClientExoApp *g_clientExoApp;

class ScriptBackend
{
  public:
    static int __stdcall GetCreatureProperty(float *out);
};

// FUNCTION: 0x0066CF60
int __stdcall ScriptBackend::GetCreatureProperty(float *out)
{
    int c;
    int mode;
    int obj;
    if (!g_pVirtualMachine->StackPopObject(&obj))
        return 0xfffffd81;
    if (!g_pVirtualMachine->StackPopInteger(&c))
        return 0xfffffd81;
    mode = 1;
    if (!g_pVirtualMachine->StackPopInteger(&mode))
        return 0xfffffd81;
    Creature *creature = g_clientExoApp->GetCreatureById(obj);
    if (!creature)
        return 0;
    {
        SmartData::Attribute<CreatureData *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification> *a = &creature->attr;
        if (a->Get())
        {
            switch (mode)
            {
            case 1: {
                CreatureData *d = a->Get();
                *out = d->props.GetTotal(c);
                return 0;
            }
            case 2: {
                CreatureData *d = a->Get();
                *out = d->props.GetBase(c);
                return 0;
            }
            case 3: {
                CreatureData *d = a->Get();
                *out = d->props.GetCurrent(c);
                return 0;
            }
            case 4: {
                CreatureData *d = a->Get();
                *out = d->props.GetModifier(c);
                return 0;
            }
            }
        }
    }
    return 0;
}
