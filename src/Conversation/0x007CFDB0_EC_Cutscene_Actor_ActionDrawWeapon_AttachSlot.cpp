extern void* g_rules;

class AnimModelLods;
class AnimBaseWield;

class AnimBase {
public:
    static int typeinfo;
};

class CAppearance {
public:
    unsigned short GetSlotBaseItem(unsigned char slot);
    char pad0[0x50];
    unsigned char gender;
    char pad1[0x58 - 0x51];
    unsigned short appearanceType;
};

class AnimBaseWield {
public:
    static int typeinfo;
    void AttachWeaponToNode(unsigned int slot, AnimModelLods* lods, unsigned short appType,
                            unsigned char gender, unsigned short a, unsigned short b);
};

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern "C" void* __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetEntity();
    CAppearance* GetAppearanceRecord();

    class ActionDrawWeapon {
    public:
        void AttachSlot(unsigned int slot, unsigned int columnHash);
        char pad0[0x10];
        Actor* actor;
    };
};
}
}

// FUNCTION: 0x007CFDB0
void EC::Cutscene::Actor::ActionDrawWeapon::AttachSlot(unsigned int slot, unsigned int columnHash)
{
    AnimModelLods* local8;
    AnimBaseWield* w = 0;
    void* inptr = actor->GetEntity();
    if (inptr != 0 && (((unsigned char*)inptr)[0x10] & 2) != 0) {
        w = (AnimBaseWield*)__RTDynamicCast(inptr, 0, &AnimBase::typeinfo, &AnimBaseWield::typeinfo, 0);
        if (w != 0) {
            CAppearance* app = actor->GetAppearanceRecord();
            if (app != 0) {
                unsigned int base = app->GetSlotBaseItem((unsigned char)slot);
                local8 = (AnimModelLods*)0xffffffff;
                bool ok = ((CRules*)g_rules)->GetInt(6, base, columnHash, (int*)&local8);
                if (ok) {
                    unsigned char gender = app->gender;
                    unsigned short appType = app->appearanceType;
                    unsigned int base0 = app->GetSlotBaseItem(0);
                    w->AttachWeaponToNode(slot & 0xff, local8, appType, gender, base0, base);
                }
            }
        }
    }
}
