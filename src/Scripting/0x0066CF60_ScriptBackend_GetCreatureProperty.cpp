#include "SmartData/Attribute.h"
#include "CVirtualMachine.h"


class CreatureProperties {
public:
    float GetTotal(unsigned int id);
    float GetBase(unsigned int id);
    float GetCurrent(unsigned int id);
    float GetModifier(unsigned int id);
};

class CreatureData {
public:
    char pad0[0x190];
    CreatureProperties props;
};



class Creature {
public:
    char pad0[0x7c4];
    SmartData::Attribute<CreatureData*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    static int __stdcall GetCreatureProperty(float* out);
};

// FUNCTION: 0x0066CF60
int __stdcall ScriptBackend::GetCreatureProperty(float* out)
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
    Creature* creature = g_clientExoApp->GetCreatureById(obj);
    if (!creature)
        return 0;
    {
        SmartData::Attribute<CreatureData*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = &creature->attr;
        if (a->Get()) {
            switch (mode) {
            case 1: {
                CreatureData* d = a->Get();
                *out = d->props.GetTotal(c);
                return 0;
            }
            case 2: {
                CreatureData* d = a->Get();
                *out = d->props.GetBase(c);
                return 0;
            }
            case 3: {
                CreatureData* d = a->Get();
                *out = d->props.GetCurrent(c);
                return 0;
            }
            case 4: {
                CreatureData* d = a->Get();
                *out = d->props.GetModifier(c);
                return 0;
            }
            }
        }
    }
    return 0;
}
