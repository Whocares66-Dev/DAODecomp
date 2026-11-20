class GFxASCharacter { public: char pad0[0x8c]; unsigned short flags; void vfunction42(char enabled); };
void FUN_0097B020();
// Sets or clears the enabled bit, then notifies FUN_0097B020.\n// FUNCTION: 0x0091FCA0
void GFxASCharacter::vfunction42(char enabled) {
    if (enabled) {
        flags |= 1;
        FUN_0097B020();
        return;
    }
    flags &= 0xfffe;
    FUN_0097B020();
}
