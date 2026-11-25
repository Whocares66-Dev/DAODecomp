#include "SmartData/Attribute.h"
#include <windows.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"



class Core {
public:
    template<class T> bool VectorContains(T* value);
    template<class T> void VectorRemoveValue(T value);
};


extern CRules* g_rules;



#include "SlotItemLocation.h"


class CommandParameterBlock {
public:
    CommandParameterBlock();
    int kind;
    int b;
    int c;
    int d;
    ECBase::ECString name;
};

class CCObject {
public:
    unsigned char QueuePlayAnimation(void* block, int a2, int a3, int a4);
};

class CCCreatureStats {
public:
    void SetAbilityGuiAttribute(int ability, int value);
};

class ScriptBackend {
public:
    int pad0[0x5c / 4];
    CCObject* creature;
    int pad1[(0xf8 - 0x60) / 4];
    std::vector<unsigned int> list;
    void ForScript_Engine_SetModalAbilityGUI(unsigned int id, int status, bool quiet);
};

// FUNCTION: 0x0071DA90
void ScriptBackend::ForScript_Engine_SetModalAbilityGUI(unsigned int id, int status, bool quiet)
{
    if (creature == 0) {
        return;
    }
    int x1;
    int x2;
    char allow;
    int value = (int)0x80000000;
    ECBase::ECString text;
    g_rules->GetString(1, id, 0x70f463fa, &text);
    x1 = 1;
    char* obj = (char*)((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0xbe0))->Get();
    void* it = ((SlotItemLocation*)(obj + 0x24))->ItemIn(0);
    if (it != 0) {
        unsigned short w = *(unsigned short*)((char*)it + 0x464);
        g_rules->GetInt(6, w, 0x74dc804, &x1);
    }
    x2 = 1;
    obj = (char*)((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0xbe0))->Get();
    it = ((SlotItemLocation*)(obj + 0x24))->ItemIn(1);
    if (it != 0) {
        unsigned short w = *(unsigned short*)((char*)it + 0x464);
        g_rules->GetInt(6, w, 0x74dc804, &x2);
    }
    if (x1 == 1 || ((allow = 0), x2 == 1)) {
        allow = 1;
    }
    Core* core = reinterpret_cast<Core*>(&list);
    if (status == 0) {
        if (core->VectorContains(&id) == 1) {
            core->VectorRemoveValue(&id);
            value = 0;
            if (text.size() != 0 && allow == 1) {
                CommandParameterBlock cpb;
                cpb.kind = 0x89;
                cpb.b = 1;
                cpb.c = 2;
                cpb.name = text;
                creature->QueuePlayAnimation(&cpb, 1, 1, 0);
            }
        }
    } else {
        if (!core->VectorContains(&id)) {
            list.push_back(id);
            value = 1;
            if (text.size() != 0 && allow == 1) {
                CommandParameterBlock cpb;
                cpb.kind = 0x88;
                cpb.b = 1;
                cpb.c = (quiet == 0);
                cpb.name = text;
                creature->QueuePlayAnimation(&cpb, 1, 1, -1);
            }
        }
    }
    reinterpret_cast<CCCreatureStats*>(this)->SetAbilityGuiAttribute(id, value);
}
