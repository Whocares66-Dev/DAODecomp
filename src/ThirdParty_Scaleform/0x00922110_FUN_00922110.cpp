void __fastcall FUN_00998ED0(void*);
class GFxEditTextCharacter {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual char* v16();
    char pad4[0x98];
    char* unk9C;
    void FUN_00922110();
};
// Notifies the associated object and marks the returned object dirty.
// FUNCTION: 0x00922110
void GFxEditTextCharacter::FUN_00922110() {
    void* p = *(void**)(unk9C + 0x11c);
    if (p) {
        FUN_00998ED0(p);
        char* result = v16();
        if (result) result[0x9ca] = 1;
    }
}
