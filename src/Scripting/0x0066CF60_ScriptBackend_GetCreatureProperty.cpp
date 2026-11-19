class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopInteger(unsigned int* out);
};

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

namespace SmartData {
class Attribute {
public:
    CreatureData* Get();
};
}

class Creature {
public:
    char pad0[0x7c4];
    SmartData::Attribute attr;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    static int __stdcall GetCreatureProperty(float* out);
};

// FUNCTION: 0x0066CF60
int __stdcall ScriptBackend::GetCreatureProperty(float* out)
{
    unsigned int c;
    unsigned int mode;
    unsigned int obj;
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
        SmartData::Attribute* a = &creature->attr;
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
