#include <xmmintrin.h>

int __cdecl rand();

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int allocator;
    wchar_t buffer[8];
    unsigned int size, capacity;
};
}

class Vector3 {
public:
    float x, y, z, w;
    static void Normalized(Vector3* __restrict out, const Vector3* v);
    static float AngleBetween(const Vector3* a, const Vector3* b);
};

class CommandParameterBlock {
public:
    CommandParameterBlock();
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    std::wstring text;
};

class CCObject {
public:
    bool HasAnimation(int id);
    int GetCurrentCommandType();
    unsigned char QueuePlayAnimation(CommandParameterBlock* block, int a2, int a3, int a4);
};

class Stub {
public:
    unsigned int GetDword_0x8();
};

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCombatData {
public:
    int pad0[1];
    int attackTargetId;
};

class CCCreature : public CCObject {
public:
    int pad0;
    SmartData::Attribute attr4;      // 0x004
    char pad1[0x120 - 0x08];
    __m128 pos120;                   // 0x120
    Vector3 pos130;                  // 0x130
    char pad2[0x2cc - 0x140];
    Stub stub2cc;                    // 0x2cc
    char pad3[0xc60 - 0x2cd];
    CCCombatData* combatData;        // 0xc60

    unsigned int ForScript_IsConjuring();
    bool InStrikingReach(CCCreature* other);
    void* GetMainHandAttackRecord();
    void* GetOffHandAttackRecord();
    int HasRangedWeapon();

    bool PlayMissEvadeReaction(void* event, void* handRecord);
};

// FUNCTION: 0x006AAE20
bool CCCreature::PlayMissEvadeReaction(void* event, void* handRecord)
{
    CCCreature* self = this;
    if (event == 0 || handRecord == 0 || *(int*)handRecord == 0)
        return false;
    if (*(int*)handRecord == 3)
    {
        CCCreature* c = g_clientExoApp->GetCreatureById(((unsigned int*)handRecord)[1]);
        if (c != 0 && c->HasAnimation(0xb5))
        {
            int cmd = c->GetCurrentCommandType();
            unsigned int conj = c->ForScript_IsConjuring();
            bool doReach = false;
            if (cmd == 0)
            {
                if (stub2cc.GetDword_0x8() == 0)
                    doReach = true;
            }
            else if (cmd == 1 && conj == 1)
            {
                CCCombatData* data = c->combatData;
                unsigned int target = data->attackTargetId;
                if (target == attr4.Get() && !c->HasRangedWeapon())
                {
                    int mainType = *(int*)c->GetMainHandAttackRecord();
                    int offType = *(int*)c->GetOffHandAttackRecord();
                    bool a = (mainType == 3 || mainType == 0);
                    bool b = (offType == 3 || offType == 0);
                    if (a && b)
                        doReach = true;
                }
            }
            if (doReach)
            {
                bool reach = true;
                if (!self->InStrikingReach(c)) reach = false;
                __declspec(align(16)) Vector3 d;
                *(__m128*)&d = _mm_sub_ps(pos120, c->pos120);
                Vector3 n;
                Vector3::Normalized(&n, (Vector3*)&d);
                float angle = Vector3::AngleBetween(&c->pos130, &n);
                if (!(angle > 30.0) && reach)
                {
                    int cid = 0xb5;
                    if (rand() % 2 == 0)
                        cid = 0xb0;
                    CommandParameterBlock block;
                    block.unk0 = cid;
                    block.unk4 = 1;
                    c->QueuePlayAnimation(&block, 1, 0, 2);
                }
            }
        }
    }
    return true;
}



