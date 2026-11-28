struct Value
{
    int x;
    Value(const Value &v) : x(v.x)
    {
    }
};
struct GFxASCharacter
{
    char pad0[0x14];
    Value value;
    int unk18;
    char pad1C[8];
    void *unk24;
    char pad28[0x7c];
    void FUN_00965110(int a, Value b);
    void RemoveDisplayObject();
    __forceinline int GetDepth() const
    {
        return unk18;
    }
};
struct GASObjectInterface
{
    virtual void v0();
    virtual void v1();
    virtual int GetType();
    GFxASCharacter *ToSprite();
};
// Forwards the stored value pair to its enclosing sprite when the embedded
// object resolves.
// FUNCTION: 0x0097B5A0
void GFxASCharacter::RemoveDisplayObject()
{
    if (unk24)
    {
        GFxASCharacter *target = ((GASObjectInterface *)((char *)unk24 + 0x6c))->ToSprite();
        if (target)
            target->FUN_00965110(GetDepth(), value);
    }
}
