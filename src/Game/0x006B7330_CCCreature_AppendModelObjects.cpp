#include "SmartData/Attribute.h"
#include <vector>
#include "SEffectsHolder.h"
#include "CGameObject.h"

// Candidate for 0x006B7330 CCCreature::AppendModelObjects.

namespace std {
template <>
class vector<unsigned int> {
public:
    void push_back(const unsigned int& value);
};
}

class AnimModelLods {
public:
    int pad0;
    unsigned int currentModel;  // 0x4
};

class AnimBaseWield;

class AnimBase {
public:
    char pad0[0x10];
    unsigned char flags;        // 0x10
    char pad1[7];
    AnimModelLods* modelLods;       // 0x18
};

class AnimBaseWield : public AnimBase {
public:
    int GetWeapon(int slot);
};

namespace SmartData {
class SmartObject { public: virtual void* GetClassInfo(); int pad4[0x54 / 4]; };
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {};
class CCCreature : public CCObject {
public:
    void AppendModelObjects(std::vector<unsigned int>* outVector);
};

// FUNCTION: 0x006B7330
void CCCreature::AppendModelObjects(std::vector<unsigned int>* outVector)
{
    AnimBaseWield* anim = (AnimBaseWield*)GetAnimation();
    if (anim != 0)
    {
        unsigned int model;
        if (anim->flags & 4)
        {
            model = anim->modelLods->currentModel;
            if (model != 0)
            {
                outVector->push_back(model);
            }
            int slot = 3;
            int count = 2;
            do
            {
                unsigned int weapon = anim->GetWeapon(slot);
                if (weapon != 0)
                {
                    outVector->push_back(weapon);
                }
                slot = slot + 1;
                count = count - 1;
            } while (count != 0);
            return;
        }
        model = anim->modelLods->currentModel;
        if (model != 0)
        {
            outVector->push_back(model);
        }
    }
}
