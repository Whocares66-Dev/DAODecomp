template <class T> struct GPoint
{
    T x, y;
};
struct GMatrix2D
{
    float m[6];
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
class ScaleformThing
{
  public:
    bool FUN_00967F80();
};
class GFxGenericCharacter;
class GFxShape
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual bool f4(GPoint<float> *, int, GFxGenericCharacter *);
};
class GFxType
{
  public:
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
class GFxGenericCharacter
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual bool f3();
    char pad4[0x20];
    GFxGenericCharacter *unk24;
    char pad28[0x20];
    GMatrix2D matrix;
    char pad60[8];
    short unk68;
    char pad6a[2];
    GFxShape *shape;
    char pad70[0x150];
    ScaleformThing *unk1c0;
    GFxGenericCharacter *FUN_0097BEE0(const GPoint<float> &, bool, GFxGenericCharacter *);
};
// Transforms a point and searches the character's parent chain.
// FUNCTION: 0x0097BEE0
GFxGenericCharacter *GFxGenericCharacter::FUN_0097BEE0(const GPoint<float> &p, bool flag, GFxGenericCharacter *stop)
{
    if (!f3())
        return 0;
    GMatrix2D m;
    GPoint<float> out;
    m.m[0] = matrix.m[0];
    m.m[1] = matrix.m[1];
    m.m[2] = matrix.m[2];
    m.m[3] = matrix.m[3];
    m.m[4] = matrix.m[4];
    m.m[5] = matrix.m[5];
    m.TransformByInverse(&out, p);
    if (unk68 == 0 && shape->f4(&out, 1, this))
    {
        GFxGenericCharacter *cur = unk24;
        while (cur)
        {
            if (((GFxType *)&cur->shape)->f2() != 2)
                return 0;
            if ((flag || ((ScaleformThing *)cur)->FUN_00967F80() || (cur->unk1c0 && cur->unk1c0->FUN_00967F80())) &&
                (!stop || stop != cur))
                return cur;
            cur = cur->unk24;
        }
    }
    return 0;
}
