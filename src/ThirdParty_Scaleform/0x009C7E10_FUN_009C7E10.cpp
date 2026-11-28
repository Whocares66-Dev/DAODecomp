#include <string.h>
class TextRef
{
  public:
    const char **text;
    bool FUN_0091F920(const char *);
};
#pragma pack(push, 4)
class Value
{
  public:
    unsigned char type;
    double number;
    int extra;
    void FUN_00983360() throw();
    ~Value() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
    Value() : type(0)
    {
    }
    Value(double d) : type(3), number(d)
    {
    }
};
#pragma pack(pop)
void __fastcall FUN_00983480(Value *, void *, const Value *) throw();
__forceinline void CopyValue(Value *out, const Value *v)
{
    typedef void(__thiscall * CopyFn)(Value *, const Value *);
    ((CopyFn)FUN_00983480)(out, v);
}
class GASObject
{
  public:
    bool vfunction7(int, TextRef *, Value *);
    int pad[8];
};
class GASColorTransformObject : public GASObject
{
  public:
    float redMultiplier, redOffset, greenMultiplier, greenOffset, blueMultiplier, blueOffset, alphaMultiplier,
        alphaOffset;
    bool FUN_009C7E10(int, TextRef *, Value *);
};
// Reads a color transform property, forwarding other names to GASObject.
// FUNCTION: 0x009C7E10
bool GASColorTransformObject::FUN_009C7E10(int a, TextRef *name, Value *out)
{
    if (!strcmp(*name->text, "redMultiplier"))
    {
        Value v(redMultiplier);
        CopyValue(out, &v);
        return true;
    }
    if (!strcmp(*name->text, "greenMultiplier"))
    {
        Value v(greenMultiplier);
        CopyValue(out, &v);
        return true;
    }
    if (!strcmp(*name->text, "blueMultiplier"))
    {
        Value v(blueMultiplier);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("alphaMultiplier"))
    {
        Value v(alphaMultiplier);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("redOffset"))
    {
        Value v(redOffset);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("greenOffset"))
    {
        Value v(greenOffset);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("blueOffset"))
    {
        Value v(blueOffset);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("alphaOffset"))
    {
        Value v(alphaOffset);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("rgb"))
    {
        Value v1, v2, v3;
        unsigned rgb = ((unsigned char)(int)redOffset << 16) | ((unsigned char)(int)greenOffset << 8) |
                       (unsigned char)(int)blueOffset;
        Value v((double)rgb);
        CopyValue(out, &v);
        return true;
    }
    return GASObject::vfunction7(a, name, out);
}
