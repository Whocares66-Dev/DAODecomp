// Candidate for 0x006B78D0 CCCreature::ApplyWieldModelTrees. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t buf[8];
    int size10;
    int res14;
    int pad18;
};
}

class ScriptBackend {
public:
    bool ForScript_IsHumanoid();
};

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, std::wstring* c);
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

class CCCreature {
public:
    static float s_wieldBodyOverlayWeight;
    void SetBodyOverlayWeightSlot0(float blend);
    void ApplyAnimationTree(int kind, std::wstring* name, bool flag);
    void ApplyWieldModelTrees(void* item, int kind);
};

// FUNCTION: 0x006B78D0
void CCCreature::ApplyWieldModelTrees(void* item, int kind)
{
    if (((ScriptBackend*)this)->ForScript_IsHumanoid())
    {
        std::wstring a;
        unsigned short id = *(unsigned short*)((char*)item + 0x464);
        g_rules->GetString(6, id, 0x8bf8fc78, &a);
        if (a.res14 != 0)
        {
            ApplyAnimationTree(kind, &a, false);
        }
        std::wstring b;
        unsigned short id2 = *(unsigned short*)((char*)item + 0x464);
        g_rules->GetString(6, id2, 0x543cc507, &b);
        int flags = 0;
        unsigned short id3 = *(unsigned short*)((char*)item + 0x464);
        g_rules->GetInt(6, id3, 0xd5b0ae22, &flags);
        if ((flags & 0x10) > 0)
        {
            SetBodyOverlayWeightSlot0(CCCreature::s_wieldBodyOverlayWeight);
        }
        else
        {
            if (b.res14 != 0)
            {
                ApplyAnimationTree(kind, &b, false);
            }
        }
    }
}
