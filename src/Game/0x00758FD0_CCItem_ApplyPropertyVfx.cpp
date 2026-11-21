#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void GetIntByRowId(int rowId, unsigned int column, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
    bool GetBool(int table, unsigned int row, unsigned int column, unsigned char* out);
};
extern CRules* g_rules;

class CDataArrays {
public:
    char pad[0x20];
    void SetInteger(int index, int value);
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int type);
    int id;
    char pad1[0x28 - 0x24];
    int durationType;
    char pad2[0x44 - 0x2c];
    unsigned int abilityId;
    char pad3[0x7c - 0x48];
    static void SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
};

class SEffectsHolder {
public:
    char pad[4];
    int AddEffect(void* effect);
};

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
    SEffectsHolder effects;
    char pad2[0x464 - 0x74];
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
                effect->abilityId = rowId;
                int creatorId = item->attr4.Get();
                CGameEffect::SetCreatorFromObjectId(effect, creatorId);
                item->effects.AddEffect(effect);
                int id = effect->id;
                item->currentVfxPropertyId = rowId;
                item->currentVfxPower = power;
                this->SetPropertyVfxId(index, id);
            }
        }
    }
}


