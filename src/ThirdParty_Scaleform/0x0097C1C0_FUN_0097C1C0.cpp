class GFxASCharacter;
class GFxCharacterX {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual GFxCharacterX* v16();
    void Fn();
    bool FUN_0092B830(GFxASCharacter*);
    int pad[688];
    int* unkAC4;
    int unkAC8;
};
class GFxASCharacter : public GFxCharacterX { public: void FUN_0097C1C0(); };
class GMemory { public: static void __stdcall Free(void*); };
// Calls the base handler and clears a reference when the returned object accepts this character.
// FUNCTION: 0x0097C1C0
void GFxASCharacter::FUN_0097C1C0() {
    GFxCharacterX::Fn();
    GFxCharacterX* p = v16();
    if (p && p->FUN_0092B830(this)) {
        int* ref = p->unkAC4;
        p->unkAC8 = 0;
        if (ref && --*ref == 0) GMemory::Free(ref);
        p->unkAC4 = 0;
    }
}
