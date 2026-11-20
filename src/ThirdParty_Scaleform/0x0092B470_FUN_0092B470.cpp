
void __fastcall FUN_009988D0(void*);
struct GFxEditTextCharacterData { char pad0[0x11c]; void* unk11C; };
struct GFxEditTextCharacter {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual GFxEditTextCharacter* f16();
    char pad4[0x98]; GFxEditTextCharacterData* data;
    char padA0[0x92a]; char unk9CA;
    void FUN_0092B470(bool enable);
};
// Updates a text flag and marks the associated character dirty.
// FUNCTION: 0x0092B470
void GFxEditTextCharacter::FUN_0092B470(bool enable) {
    void* p = data->unk11C;
    if (p) {
        if (enable) *(unsigned short*)((char*)p + 0x64) |= 0x100;
        else FUN_009988D0(p);
        GFxEditTextCharacter* result = f16();
        if (result) result->unk9CA = 1;
    }
}

