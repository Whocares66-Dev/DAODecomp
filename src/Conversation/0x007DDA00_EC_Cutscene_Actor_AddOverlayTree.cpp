#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    char pad[28];
};
}


extern CRules* g_rules;

namespace EC {
namespace Cutscene {
class Actor {
public:
    void AddOverlayTree();
    void AddAnimationTree(void* animName);

    char pad0[0x1C];
    int actorId;
    char pad1[0x28 - 0x20];
    std::wstring modelResRef;
    char pad2[0x3E0 - 0x28 - sizeof(std::wstring)];
    unsigned short appearanceType;
};
}
}

// FUNCTION: 0x007DDA00
void EC::Cutscene::Actor::AddOverlayTree()
{
    std::wstring name;
    if (g_rules->GetString(2, appearanceType, 0x4375dac6, &name))
        AddAnimationTree(&name);
}
