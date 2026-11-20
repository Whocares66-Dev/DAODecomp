// best attempt, score 8 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 8, only name warnings). NAME: 0x004C3420 library name std::operator+ cannot be right: the call is thiscall (ecx = lhs wstring, pushes rhs then the hidden return pointer, returns it in eax), which only a member wstring::operator+ reproduces; a free std::operator+(const wstring&, const wchar_t*) gives different bytes (pushes lhs on stack). Candidate uses the member form with return by value. Other matched shapes: goto-based bool ok, AnimBase with unk84/unk88 vtable slots, F7 struct copy for the 1.0f speeds.
// Candidate for 0x00A6B2B0 MovementAnimController::LoadAppearance.

namespace std {
class wstring {
public:
    int pad0[5];
    unsigned int size;
    int capacity;
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wchar_t* b) const;
    void FUN_004C3F90(unsigned int n);
    void append(const wchar_t* s);
};
}

namespace ECResMan {
class ResMan {
public:
    bool HasResource(const std::wstring& name);
};
ResMan* Manager();
}

class AnimBase {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
    virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
    virtual void unk70(); virtual void unk74(); virtual void unk78(); virtual void unk7C();
    virtual void PlayLeafClipNames(const char* names);
    virtual void unk84();
    virtual void unk88(std::wstring* name, float a, float b, int c);
};

class LeanController {
public:
    virtual ~LeanController();
    LeanController();
    char pad0[0x30 - 4];
};

class InclineController {
public:
    virtual ~InclineController();
    InclineController();
    char pad0[0xc - 4];
};

class CRules {
public:
    int FindRow(unsigned int tableId, unsigned int key);
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};
extern CRules* g_rules;

class MovementAnimController {
public:
    virtual ~MovementAnimController();
    char pad0[0x10 - 4];
    AnimBase* animBase;
    LeanController* lean;
    InclineController* incline;
    unsigned short appearanceRow;
    char pad1[2];
    float animSpeeds[4];
    float gameSpeeds[3];
    char pad2[0x6C - 0x3C];
    bool combat;
    char pad3[0x140 - 0x6D];
    std::wstring movementTreeName;
    std::wstring combatTreeName;
    std::wstring* currentTreeName;
    void LoadAppearance(unsigned short param, char param2);
};

struct F7 {
    float v[7];
};

// FUNCTION: 0x00A6B2B0
void MovementAnimController::LoadAppearance(unsigned short param, char param2)
{
    if (appearanceRow != param) {
        if (lean) {
            delete lean;
            lean = 0;
        }
        if (incline) {
            delete incline;
            incline = 0;
        }
        bool has = g_rules->FindRow(2, param) != -1;
        if (has) {
            lean = new LeanController();
            incline = new InclineController();
        }
        appearanceRow = param;
        bool ok;
        if (g_rules->GetString(2, param, 0xeb48d02a, &movementTreeName)) {
            if (g_rules->GetString(2, appearanceRow, 0x75f492ec, &combatTreeName)) {
                ok = true;
                goto afterOk;
            }
        }
        ok = false;
    afterOk:
        if (movementTreeName.size > 0) {
            movementTreeName.FUN_004C3F90(movementTreeName.size - 4);
        }
        if (combatTreeName.size > 0) {
            combatTreeName.FUN_004C3F90(combatTreeName.size - 4);
        }
        if (ok && param2 == 2) {
            bool fem;
            fem = ECResMan::Manager()->HasResource(movementTreeName + L"_fem.anb");
            if (fem) {
                movementTreeName.append(L"_fem");
            }
            fem = ECResMan::Manager()->HasResource(combatTreeName + L"_fem.anb");
            if (fem) {
                combatTreeName.append(L"_fem");
            }
        }
        AnimBase* ab = animBase;
        ab->unk88(currentTreeName, 0.0f, 4.0f, 0);
        F7 ones = { { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f } };
        *(F7*)animSpeeds = ones;
        combat = false;
        g_rules->GetFloat(2, appearanceRow, 0x7fb8c4e9, &animSpeeds[2]);
        g_rules->GetFloat(2, appearanceRow, 0x10727878, &animSpeeds[3]);
        g_rules->GetFloat(2, appearanceRow, 0xcd9cc343, &animSpeeds[0]);
        g_rules->GetFloat(2, appearanceRow, 0xbd6d4446, &animSpeeds[1]);
        g_rules->GetFloat(2, appearanceRow, 0x958f23c8, &gameSpeeds[0]);
        g_rules->GetFloat(2, appearanceRow, 0xa0dcd78c, &gameSpeeds[1]);
        g_rules->GetFloat(2, appearanceRow, 0xdc3ebb2, &gameSpeeds[2]);
    }
}
