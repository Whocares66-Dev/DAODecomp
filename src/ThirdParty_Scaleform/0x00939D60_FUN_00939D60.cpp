struct GASObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual int vfunction12(int a);
};
struct GASSuperObject {
    char pad0[0x20];
    void* unk20;
    int vfunction12(int a);
};
// Forwards the call through the object at offset 0x20 and its interface at +0x10.
// FUNCTION: 0x00939D60
int GASSuperObject::vfunction12(int a) {
    return reinterpret_cast<GASObject*>(static_cast<char*>(unk20) + 0x10)->vfunction12(a);
}


