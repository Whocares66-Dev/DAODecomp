class CAppearance;
class AnimModelLods;

class CAppearance {
public:
    unsigned short GetSlotBaseItem(unsigned char slot);
    char pad0[0x50];
    unsigned char gender;
    char pad1[7];
    unsigned short appearanceType;
};

class AnimBaseWield {
public:
    bool AttachWeaponToNode(unsigned int slot, AnimModelLods* lod, unsigned short appType,
                            unsigned char gender, unsigned short slot0, unsigned short slotP3);
    char pad0[0x10];
    unsigned char flags;
};

// FUNCTION: 0x006A1350
bool AttachWeaponPart(AnimBaseWield* param_1, CAppearance* param_2, unsigned char param_3, unsigned char param_4)
{
    bool result = false;
    if (param_1 != 0 && (param_1->flags & 2) != 0 && param_2 != 0) {
        unsigned char gender = param_2->gender;
        unsigned short appType = param_2->appearanceType;
        unsigned short s0 = param_2->GetSlotBaseItem(0);
        unsigned short sp3 = param_2->GetSlotBaseItem(param_3);
        result = param_1->AttachWeaponToNode(param_3, (AnimModelLods*)param_4, appType, gender, s0, sp3);
    }
    return result;
}
