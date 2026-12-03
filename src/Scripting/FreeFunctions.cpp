#include "SmartData/Attribute.h"
#include "CVirtualMachine.h"

// From src/Scripting/0x00655170_ScriptBackend_SetFacing.cpp
#include "CCObject.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "CreatureProperties.h"
#include "MovementController.h"
#include "Math/Vector3.h"

// FUNCTION: 0x00655170
void __cdecl SetFacing(CCObject *param_1, Vector3 *param_2)
{
    if (!param_1->IsActive())
    {
        param_1->SetOrientation((const __m128 *)param_2);
        return;
    }
    CCCreature *pvVar3 = param_1->GetCreature();
    if (pvVar3 != 0)
    {
        pvVar3->movementController.SetDesiredFacing(&param_2->x);
        return;
    }
    param_1->SetFacingAngle(Vector3::ToAngle(*param_2));
}

// From src/Scripting/0x0066CF60_ScriptBackend_GetCreatureProperty.cpp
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
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (!creature)
        return 0;
    {
        SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *a = &creature->stats;
        if (a->Get())
        {
            switch (mode)
            {
            case 1: {
                CCCreatureStats *d = a->Get();
                *out = d->properties.GetTotal(c);
                return 0;
            }
            case 2: {
                CCCreatureStats *d = a->Get();
                *out = d->properties.GetBase(c);
                return 0;
            }
            case 3: {
                CCCreatureStats *d = a->Get();
                *out = d->properties.GetCurrent(c);
                return 0;
            }
            case 4: {
                CCCreatureStats *d = a->Get();
                *out = d->properties.GetModifier(c);
                return 0;
            }
            }
        }
    }
    return 0;
}
