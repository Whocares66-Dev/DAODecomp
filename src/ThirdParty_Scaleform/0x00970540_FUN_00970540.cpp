class GFxButtonCharacter {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual char* vf16();
    char pad04[0x8b];
    char unk8F;
    char pad90[0x10];
    void*** unkA0;
    unsigned unkA4;
    int unkA8;
    int unkAC, unkB0, unkB4;
    void FUN_00970540();
};
// Clears state and updates each child before marking the associated object.
// FUNCTION: 0x00970540
void GFxButtonCharacter::FUN_00970540() {
    unsigned count = unkA4;
    unsigned i = 0;
    unkAC = 0; unkB0 = 0; unkB4 = 0; unk8F = 0;
    if (i < count) do {
        void** child = unkA0[i];
        ((void (__thiscall *)(void**))((void**)child[0])[25])(child);
    } while (++i < count);
    vf16()[0x9ca] = 1;
}
