class CCCreature;
class CCObject;

class AIMaster {
public:
    void ForScript_SetAILevel(CCCreature* creature, int level);
};

class GroupHostility {
public:
    int IsCreatureHostile(CCCreature* a, CCCreature* b);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
    char pad0[0x1ac];
    AIMaster* aiMaster;
    GroupHostility* groupHostility;
};
extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int QueueStartConversation(int targetId, void* name, int a, int b);
    char pad0[0x2b0];
    int unk2b0;
};

class CCObject {
public:
    char pad0[4];
};

class Orders {
public:
    static void OrderReceived(CCObject* param_1, unsigned param_2);
    static void __stdcall Talk(int creatureId, int targetId, int extra);
};

// FUNCTION: 0x007F64C0
void __stdcall Orders::Talk(int creatureId, int targetId, int extra)
{
    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(creatureId);
    CCCreature* target = (CCCreature*)g_clientExoApp->GetCreatureById(targetId);
    if (creature != 0 && target != 0) {
        if (g_clientExoApp->groupHostility->IsCreatureHostile(target, creature) == 0) {
            if (target->unk2b0 == 0) {
                g_clientExoApp->aiMaster->ForScript_SetAILevel(target, 1);
            }
            creature->QueueStartConversation(targetId, 0, 0, extra);
            Orders::OrderReceived((CCObject*)creature, (unsigned)targetId);
        }
    }
}
