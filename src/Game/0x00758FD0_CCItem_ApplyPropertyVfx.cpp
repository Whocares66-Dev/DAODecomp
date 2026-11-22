#include "CRules.h"  // verified class header (tools/adopt.py)
// Local declaration supplement until the shared CGameEffect declaration includes
// the static object-ID helper (0x0079F410). SetCreator itself is unchanged.
#define SetCreator(arg) SetCreator(arg); static void __cdecl SetCreatorFromObjectId(CGameEffect*, int)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#undef SetCreator

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

extern CRules* g_rules;

class CCCreature {
public:
    char pad0[0x7f0];
    int field7f0;
    bool InPartyByte();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCItem {
public:
    int pad0;
    SmartData::Attribute attr4;
    char pad1[0x70 - 0x14];
    char effects[sizeof(SEffectsHolder)]; // embedded abstract base subobject
    char pad2[0x464 - 0x70 - sizeof(SEffectsHolder)];
    unsigned short baseItem;
    char pad3[0x4a8 - 0x466];
    unsigned int wearerId;
    char pad4[0x6d8 - 0x4ac];
    int currentVfxPropertyId;
    unsigned int currentVfxPower;
    void SetPropertyVfxId(unsigned int index, int vfxId);
    void RemovePropertyVfx(CCItem* item);
    void ApplyPropertyVfx(void* item, int index, unsigned int propertyId, int power);
};

// FUNCTION: 0x00758FD0
void CCItem::ApplyPropertyVfx(void* itemArg, int index, unsigned int propertyId, int power)
{
    CCItem* item = (CCItem*)itemArg;
    if (item->wearerId != 0xffffffff) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(item->wearerId);
        if (creature != 0) {
            if (creature->field7f0 != 0) {
                if (creature->InPartyByte()) {
                    return;
                }
            }
            unsigned int rowId = propertyId;
            if (rowId != (unsigned int)item->currentVfxPropertyId) {
                unsigned char flag = 0;
                unsigned int base = item->baseItem;
                g_rules->GetBool(6, (unsigned short)base, 0x6e6f65b3, &flag);
                if ((unsigned int)power < item->currentVfxPower || flag != 0) {
                    this->SetPropertyVfxId(index, -1);
                    return;
                }
                C2DASource* table = g_rules->gdaStore->FindTable(0x6b);
                int tmp = 0;
                table->GetIntByRowId(rowId, 0x4fe5e973, &tmp);
                propertyId = 0;
                table->GetIntByRowId(rowId, 0x9512145e, (int*)&propertyId);
                if (propertyId == 0) {
                    return;
                }
                CGameEffect* effect = new CGameEffect(4);
                if (effect == 0) {
                    return;
                }
                this->RemovePropertyVfx(item);
                effect->durationType = 4;
                effect->SetInteger(0, propertyId);
                *(unsigned int*)((char*)effect + 0x44) = rowId;
                int creatorId = item->attr4.Get();
                CGameEffect::SetCreatorFromObjectId(effect, creatorId);
                ((SEffectsHolder*)item->effects)->AddEffect(effect);
                int id = *(int*)((char*)effect + 0x20);
                item->currentVfxPropertyId = rowId;
                item->currentVfxPower = power;
                this->SetPropertyVfxId(index, id);
            }
        }
    }
}
