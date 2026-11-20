struct GASValue {
    unsigned char type;
    int data0, data1, data2;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00983360();
    void FUN_00980BA0(void*, unsigned char);
};
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);
struct GASEnvironment { char* unk0; };
struct GASObjectInterface {
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    GASValue* FUN_009203E0(GASValue*, GASEnvironment*);
};
// Retrieves a value through the object interface and converts it to the output.
// FUNCTION: 0x009203E0
GASValue* GASObjectInterface::FUN_009203E0(GASValue* out, GASEnvironment* env) {
    GASValue value;
    char* name = env->unk0 + 0x128;
    value.type = 0;
    if (vf13(env, name, &value))
        value.FUN_00983020(out, 0);
    else
        out->FUN_00980BA0(0, 0);
    if (value.type >= 5) value.FUN_00983360();
    return out;
}



