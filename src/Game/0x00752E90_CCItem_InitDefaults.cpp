// Candidate for 0x00752E90 CCItem::InitDefaults.

class SmartAttr {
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
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(int value);
    int pad[3];
};

class SmartObjStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void RegisterClass();
    int pad[(0x428 - 4) / 4];
};

class CItemStub {
public:
    virtual void vf00();
    virtual void SetBaseItem(int baseItem);
    int pad[(0x68 - 4) / 4];
};

class ItemLocation {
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
    virtual void vf28(void* item);
};

class CCItem {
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
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();

    int pad0[(0x18 - 4) / 4];
    SmartObjStub smartObj;        // 0x18
    CItemStub item;               // 0x440
    int wearerId;                 // 0x4A8 (pad1 before it)
    int pad1;                     // 0x4AC
    unsigned char droppable;      // 0x4B0
    unsigned char stealable;      // 0x4B1
    char pad2[2];                 // 0x4B2
    int bodyTintMaskOverride;     // 0x4B4
    int bodyTintOverride;         // 0x4B8
    char pad3[0x4E8 - 0x4BC];
    ItemLocation* location;       // 0x4E8
    char pad4[0x4FC - 0x4EC];
    SmartAttr materialType;       // 0x4FC
    SmartAttr materialProgression;// 0x50C
    char pad5[0x5A8 - 0x51C];
    SmartAttr cost;               // 0x5A8
    int baseCost;                 // 0x5B8
    int invSubgroup;              // 0x5BC
    SmartAttr storeFlag;          // 0x5C0
    SmartAttr defaultAmmo;        // 0x5D0
    SmartAttr damaged;            // 0x5E0
    char pad6[0x610 - 0x5F0];
    SmartAttr unique;             // 0x610
    SmartAttr newlyAcquired;      // 0x620
    SmartAttr irremovable;        // 0x630
    SmartAttr indestructible;     // 0x640
    SmartAttr infiniteStock;      // 0x650
    SmartAttr abilityId;          // 0x660
    SmartAttr recipeId;           // 0x670
    char pad7[0x6D8 - 0x680];
    int currentVfxPropertyId;     // 0x6D8
    unsigned int currentVfxPower; // 0x6DC

    void InitDefaults(int baseItem);
};

// FUNCTION: 0x00752E90
void CCItem::InitDefaults(int baseItem)
{
    vf68();
    smartObj.RegisterClass();
    item.SetBaseItem(baseItem);
    abilityId.SetValue(200000);
    if (location != 0) {
        location->vf28(this);
    }
    vf64();
    recipeId.SetValue(0);
    infiniteStock.SetValue(0);
    droppable = 0;
    stealable = 0;
    materialType.SetValue(0);
    materialProgression.SetValue(0);
    location = 0;
    wearerId = -1;
    pad1 = 0;
    defaultAmmo.SetValue(0);
    damaged.SetValue(0);
    unique.SetValue(0);
    newlyAcquired.SetValue(0);
    irremovable.SetValue(0);
    indestructible.SetValue(0);
    currentVfxPropertyId = 200000;
    currentVfxPower = 0;
    cost.SetValue(0);
    baseCost = 0;
    storeFlag.SetValue(0);
    bodyTintMaskOverride = 0;
    bodyTintOverride = 0;
    recipeId.SetValue(0);
    invSubgroup = 0;
}
