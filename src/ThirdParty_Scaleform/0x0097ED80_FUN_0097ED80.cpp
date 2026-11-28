struct GFxSprite;
struct Inner
{
    GFxSprite *ToOuter();
};
struct Outer
{
    char pad[0x6c];
    Inner inner;
};
__forceinline GFxSprite *GetSprite(Outer *p)
{
    return p->inner.ToOuter();
}
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size, capacity;
    void Clear();
};
struct FUN_0097ED80_Object;
struct ReleaseVtbl
{
    void *a;
    void(__fastcall *release)(void *, int);
};
struct ReleaseObject
{
    int a, b;
    ReleaseVtbl *vtable;
};
struct ResourceId
{
    unsigned value;
    ResourceId(unsigned v) : value(v)
    {
    }
};
struct Cxform
{
    float a, b, c, d, e, f, g, h;
};
struct Matrix
{
    float a, b, c, d, e, f;
};
struct PositionInfo
{
    int data[19];
    ReleaseObject *ref;
    void FUN_009175B0(ResourceId, unsigned, bool, const Cxform &, bool, const Matrix &, float, unsigned short,
                      unsigned);
};
struct GFxSprite
{
    void *AddDisplayObject(PositionInfo *, int, GArrayDataBase<int> *, int, int, int, int, int, FUN_0097ED80_Object *);
};
void *__fastcall FUN_0097B210(void *);
struct FUN_0097ED80_Object
{
    char pad0[0x14];
    int unk14;
    char pad18[8];
    float unk20;
    Outer *unk24;
    Cxform unk28;
    Matrix unk48;
    int unk60, unk64;
    unsigned short unk68;
    __forceinline float GetRatio() const
    {
        return unk20;
    }
    __forceinline const Cxform &GetCxform() const
    {
        return unk28;
    }
    __forceinline const Matrix &GetMatrix() const
    {
        return unk48;
    }
    __forceinline unsigned short GetClipDepth() const
    {
        return unk68;
    }
    void *FUN_0097ED80(int, unsigned, int);
};
// Adds a display object to the enclosing sprite and returns its associated
// object.
// FUNCTION: 0x0097ED80
void *FUN_0097ED80_Object::FUN_0097ED80(int a, unsigned b, int c)
{
    GFxSprite *sprite = GetSprite(unk24);
    if (sprite && b <= 0x7efffffd)
    {
        GArrayDataBase<int> array = {0, 0, 0};
        PositionInfo pos;
        pos.FUN_009175B0(unk14, b, 1, GetCxform(), 1, GetMatrix(), GetRatio(), GetClipDepth(), 0);
        void *result = FUN_0097B210(sprite->AddDisplayObject(&pos, a, &array, c, 1, -1, 0, 0, this));
        if (pos.ref)
            pos.ref->vtable->release(pos.ref, 0);
        array.Clear();
        return result;
    }
    return 0;
}
