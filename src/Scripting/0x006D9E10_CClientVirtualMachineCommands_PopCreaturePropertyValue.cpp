#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(void* out);
};
extern CVirtualMachine* g_VirtualMachine;

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CreatureProperties {
public:
    float GetTotal(int id);
    float GetBase(int id);
    float GetCurrent(int id);
    float GetModifier(int id);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CClientVirtualMachineCommands {
public:
    static int __stdcall PopCreaturePropertyValue(void* out);
};

// FUNCTION: 0x006D9E10
int __stdcall CClientVirtualMachineCommands::PopCreaturePropertyValue(void* out)
{
    unsigned int objectId;
    int level;
    int type;
    if (!g_VirtualMachine->StackPopObject(&objectId))
        return -0x27f;
    if (!g_VirtualMachine->StackPopInteger(&level))
        return -0x27f;
    type = 1;
    if (!g_VirtualMachine->StackPopInteger(&type))
        return -0x27f;
    int creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature == 0)
        return 0;
    SmartData::Attribute* attr = (SmartData::Attribute*)(creature + 0x7c4);
    if (attr->Get() == 0)
        return 0;
    switch (type) {
    case 1: {
        void* p = attr->Get();
        *(float*)out = ((CreatureProperties*)((char*)p + 0x190))->GetTotal(level);
        return 0;
    }
    case 2: {
        void* p = attr->Get();
        *(float*)out = ((CreatureProperties*)((char*)p + 0x190))->GetBase(level);
        return 0;
    }
    case 3: {
        void* p = attr->Get();
        *(float*)out = ((CreatureProperties*)((char*)p + 0x190))->GetCurrent(level);
        return 0;
    }
    case 4: {
        void* p = attr->Get();
        *(float*)out = ((CreatureProperties*)((char*)p + 0x190))->GetModifier(level);
        return 0;
    }
    }
    return 0;
}
