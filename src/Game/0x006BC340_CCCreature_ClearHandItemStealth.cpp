// Candidate for 0x006BC340 CCCreature::ClearHandItemStealth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCItem {
public:
    bool ApplyLastOnHitPropertyVfx(void* outer_item);
};

class CCCreature {
public:
    static void __cdecl RemoveItemStealthEffect(void* item);
    static void ClearHandItemStealth(void* item);
};

// FUNCTION: 0x006BC340
void CCCreature::ClearHandItemStealth(void* item)
{
    RemoveItemStealthEffect(item);
    reinterpret_cast<CCItem*>(item)->ApplyLastOnHitPropertyVfx(item);
}
