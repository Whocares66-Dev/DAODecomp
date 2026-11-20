#include <windows.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

class PropertyValue {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual float GetValue();
};

class CreatureProperties {
public:
    int pad0;
    PropertyValue** begin;
    PropertyValue** end;
    static PropertyValue* const s_def;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    PropertyValue*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    PropertyValue* const* Ptr(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_def;
    }
    void* GetProperty(unsigned int index);
};

PropertyValue* const CreatureProperties::s_def = 0;

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;
};

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute stats;
    CCCreatureStats* GetStats();
};

class CObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual CCCreature* vslot10();
};

class CClientExoApp {
public:
    CObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

__forceinline float LookupValue(CreatureProperties& props) {
    PropertyValue* const* e = props.Ptr(0xb);
    if (*e != 0) {
        return (*(PropertyValue**)props.GetProperty(0xb))->GetValue();
    }
    return 0.0f;
}

class ClientScriptCommand {
public:
    int GETARMOUR(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9D20
int ClientScriptCommand::GETARMOUR(int commandId, int argumentCount)
{
    int value = 0;
    unsigned int objectId = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    CObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0 && obj->vslot10() != 0) {
        CCCreature* creature = obj->vslot10();
        if (creature->GetStats() != 0) {
            value = (int)LookupValue(creature->stats.Get()->properties);
        }
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
