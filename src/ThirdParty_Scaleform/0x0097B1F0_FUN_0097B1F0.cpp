struct GFxCharacter {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual GFxCharacter* v16();
    char pad[0xe4];
    char unkE8;
    bool FUN_0097B1F0();
};
// Tests a byte on the character returned by virtual slot 0x40.
// FUNCTION: 0x0097B1F0
bool GFxCharacter::FUN_0097B1F0() {
    GFxCharacter* p = (GFxCharacter*)((char*)this - 0x10);
    return p->v16()->unkE8 == 0;
}
