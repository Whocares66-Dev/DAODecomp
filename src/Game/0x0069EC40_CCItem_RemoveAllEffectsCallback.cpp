// Candidate for 0x0069EC40 CCItem::RemoveAllEffectsCallback.

class Effects {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void RemoveAllEffects();
};

class CCItem {
public:
    int pad0[0x70 / 4];
    Effects effects;
    static void RemoveAllEffectsCallback(void* item);
};

// FUNCTION: 0x0069EC40
void CCItem::RemoveAllEffectsCallback(void* item)
{
    ((CCItem*)item)->effects.RemoveAllEffects();
}
