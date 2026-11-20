struct GASValue {
    unsigned char type;
    int data1, data2, data3;
    void FUN_00983360();
};
struct GASObject;
struct GASRefVTable {
    void (__thiscall *AddRef)(GASObject*);
    void (__fastcall *Release)(GASObject*, int);
};
struct GASEnvironmentData { char pad[0x120]; };
struct GASEnvironment { GASEnvironmentData* data; };
struct GASObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(GASEnvironment*, void*, GASValue*, unsigned char*);
    GASObject* unk4;
    GASRefVTable* unk8;
    void FUN_00920440(GASEnvironment*, GASObject*);
};
// Sets the object's referenced object, initializing a property on first assignment.
// FUNCTION: 0x00920440
void GASObject::FUN_00920440(GASEnvironment* env, GASObject* obj) {
    if (!unk4) {
        unsigned char flags = 3;
        GASValue value;
        value.type = 10;
        v12(env, &env->data->pad[0x120], &value, &flags);
        if (value.type >= 5) value.FUN_00983360();
    }
    if (obj) obj->unk8->AddRef(obj);
    if (unk4) unk4->unk8->Release(unk4, 0);
    unk4 = obj;
}


