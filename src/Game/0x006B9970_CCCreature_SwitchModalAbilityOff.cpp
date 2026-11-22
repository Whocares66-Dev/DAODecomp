// Candidate for 0x006B9970 CCCreature::SwitchModalAbilityOff.

#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    wchar_t buf[8];
    int m10;
    unsigned int size;
    int m18;
};
}

class CDataArrays {
public:
    virtual ~CDataArrays();
    int unk4[7];
    void SetInteger(unsigned int index, int value);
    void SetObject(unsigned int index, unsigned int objectId);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    unsigned int target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class CCCreature;
struct AnimationBlock;

class CCObject : public CGameObject {
public:
    __forceinline unsigned int GetId() { return CGameObject_data.Get(); }
    void RunEventScript(CScriptEvent*& ev);
    int GetCurrentCommandType();
    int QueuePlayAnimation(AnimationBlock* block, int a2, int a3, int a4);
};

class CCCreature : public CCObject {
public:
    void ApplyAnimationTree(int kind, const std::wstring& name, bool flag);
    void SwitchModalAbilityOff(unsigned int abilityId);
};

struct AnimationBlock {
    int type;
    int target;
    int kind;
    float speed;
    std::wstring name;
    __forceinline AnimationBlock() { speed = 1.0f; }
};

extern CRules* g_rules;

// FUNCTION: 0x006B9970
void CCCreature::SwitchModalAbilityOff(unsigned int abilityId)
{
    CScriptEvent* ev = new CScriptEvent();
    CScriptEvent* event = ev;
    event->creator = GetId();
    ev->type = 0x23;
    ev->SetInteger(0, 0x19);
    ev->SetInteger(1, abilityId);
    ev->SetObject(0, GetId());
    ev->SetObject(1, GetId());
    RunEventScript(ev);
    std::wstring animationName;
    g_rules->GetString(1, abilityId, 0x70f463fa, &animationName);
    if (animationName.size != 0)
    {
        bool idle = GetCurrentCommandType() == 0;
        if (idle)
        {
            AnimationBlock block;
            block.kind = 2;
            block.type = 0x89;
            block.target = 1;
            block.name = animationName;
            QueuePlayAnimation(&block, 1, 1, 0);
        }
        else
        {
            CCCreature* creature = reinterpret_cast<CCCreature*>(vf10());
            if (creature != 0)
                creature->ApplyAnimationTree(2, animationName, false);
        }
    }
}
