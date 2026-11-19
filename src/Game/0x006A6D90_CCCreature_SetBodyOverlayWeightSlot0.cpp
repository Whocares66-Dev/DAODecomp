// Candidate for 0x006A6D90 CCCreature::SetBodyOverlayWeightSlot0.

class AnimBase;
class AnimWeightRequests;
class Equipment;
class CRules;
class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;  // 0x58
};

class Item {
public:
    char pad0[0x464];
    unsigned short unk464;  // 0x464
};

class SlotItemLocation {
public:
    Item* ItemIn(int slot);
};

class Equipment {
public:
    char pad0[0x24];
    SlotItemLocation slots;  // 0x24
};

namespace SmartData {
    class Attribute {
    public:
        Equipment* Get();
        int unk[4];
    };
}

namespace std {
    class wstring {
    public:
        char buf[16];
        int unk10;
        int size;
        int unk18;
        wstring();
        ~wstring();
    };
}

class AnimWeightRequests {
public:
    void SetRequest(unsigned int slot, int mode, float weight, float blendTime);
};

class AnimBase {
public:
    void SetWeightRequest(int slot, int mode, float value, float blend);
};

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
    static float __cdecl GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
};

extern CRules* g_rules;

class CCCreature {
public:
    char pad0[0x154];
    AnimBase* unk154;                       // 0x154
    char pad1[0x7b0 - 0x158];
    CAppearance* appearance;                // 0x7B0
    char pad2[0xb29 - 0x7b4];
    bool combatSpeed;                       // 0xB29
    char pad3[0xbe0 - 0xb2a];
    SmartData::Attribute equipment;         // 0xBE0

    unsigned char GetGender();
    void SetBodyOverlayWeightSlot0(float blend);
};

// FUNCTION: 0x006A6D90
void CCCreature::SetBodyOverlayWeightSlot0(float blend)
{
    if (unk154 == 0)
        return;
    unsigned short ty = appearance->appearanceType;
    bool c = (ty == 3);
    bool bVar3 = c && (GetGender() == 2);
    bool bVar1 = combatSpeed;
    if (!bVar3)
    {
        Equipment* pEVar5 = equipment.Get();
        Item* iVar6 = pEVar5->slots.ItemIn(4);
        bool bOk = true;
        if (iVar6 != 0)
        {
            std::wstring local_2c;
            unsigned short u = iVar6->unk464;
            g_rules->GetString(6, u, 0x543cc507, &local_2c);
            if (local_2c.size != 0 && !bVar1)
            {
                unk154->SetWeightRequest(0, 1, CRules::GetGlobalFloat(0x13, 0x3fc13de1, 0.1f), blend);
                bOk = false;
            }
        }
        if (!bOk)
            return;
        ((AnimWeightRequests*)((char*)unk154 + 0x208))->SetRequest(0, 1, 0.0f, blend);
    }
    else
    {
        Equipment* pEVar5 = equipment.Get();
        Item* iVar6 = pEVar5->slots.ItemIn(4);
        float local_30 = 0.0f;
        if (!bVar1 && iVar6 != 0)
        {
            int uVar2 = iVar6->unk464;
            if (uVar2 >= 9)
            {
                if (uVar2 > 11)
                {
                    if (uVar2 == 12)
                        local_30 = 0.2f;
                    else
                        local_30 = 0.1f;
                }
                else
                    local_30 = 0.15f;
            }
            else
                local_30 = 0.1f;
        }
        ((AnimWeightRequests*)((char*)unk154 + 0x208))->SetRequest(0, 1, local_30, blend);
    }
}
