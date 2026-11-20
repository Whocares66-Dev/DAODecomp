// Candidate for 0x00964EF0 FUN_00964EF0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Stand-in for the object at GFxSprite+0x9C; its method is the unnamed callee FUN_0094E080 (__thiscall, ret 4).
struct GFxSprite_Unk9C {
    void FUN_0094E080(int a);
};

struct GFxSprite {
    char pad0[0x9C];
    GFxSprite_Unk9C* field_0x9C;
    // Forwards its one stack argument to FUN_0094E080 on the object at +0x9C.
    void FUN_00964EF0(int a);
};

// FUNCTION: 0x00964EF0
void GFxSprite::FUN_00964EF0(int a)
{
    this->field_0x9C->FUN_0094E080(a);
}
