// Candidate for 0x0069EC50 CCItem::ApplyAllEffectsCallback.

class Effects {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void ApplyAllEffects(int);
    virtual void RemoveAllEffects();
};

class CCItem {
public:
    int pad0[0x70 / 4];
    Effects effects;
    static void ApplyAllEffectsCallback(void* item);
};

// FUNCTION: 0x0069EC50
void CCItem::ApplyAllEffectsCallback(void* item)
{
    ((CCItem*)item)->effects.ApplyAllEffects(0);
}
