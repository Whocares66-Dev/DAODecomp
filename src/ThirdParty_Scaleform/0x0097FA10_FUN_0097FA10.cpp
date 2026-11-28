struct GFxASCharacter
{
    int pad0[0x22];
    struct State
    {
        void FUN_0097F8D0(int *p);
    } state;
    void FUN_0097C210(int value);
    void FUN_0097FA10(void *p);
};

// Forwards a nonzero value from the supplied object, then updates the embedded
// state at +0x88.
// FUNCTION: 0x0097FA10 GFxASCharacter::FUN_0097FA10
void GFxASCharacter::FUN_0097FA10(void *p)
{
    int value = *(int *)((char *)p + 0x84);
    if (value)
        FUN_0097C210(value);
    state.FUN_0097F8D0((int *)((char *)p + 0x88));
}
