class Stub {
public:
    void* GetAddress_0xC();
};

class CCItem {
public:
    char pad0[0x680];
    Stub properties;  // 0x680
    bool AddProperty(int propertyId, int power, int effectId, int vfxId);
    void ApplyProperty(void* target, void* item, int index);
};

class CCCreature {
public:
    void ForScript_AddItemProperty(CCItem* item, int propertyId, int power);
};

// FUNCTION: 0x006AC9A0
void CCCreature::ForScript_AddItemProperty(CCItem* item, int propertyId, int power)
{
    if (item->AddProperty(propertyId, power, -1, -1) == true)
    {
        int* range = (int*)item->properties.GetAddress_0xC();
        int count;
        if (range[1] == 0)
        {
            count = 0;
        }
        else
        {
            count = (range[2] - range[1]) >> 4;
        }
        item->ApplyProperty(this, item, count - 1);
    }
}
