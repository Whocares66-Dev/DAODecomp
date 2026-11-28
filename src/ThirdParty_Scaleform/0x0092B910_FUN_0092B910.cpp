template <class T> struct GPoint
{
    T x, y;
    __forceinline GPoint &operator=(const GPoint &r)
    {
        x = r.x;
        y = r.y;
        return *this;
    }
};
struct GMatrix2D
{
    float a, b, c, d, e, f;
    void Transform(GPoint<float> *, const GPoint<float> &) const;
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
__forceinline GPoint<float> Inverse(const GMatrix2D &m, const GPoint<float> &p)
{
    GPoint<float> r;
    m.TransformByInverse(&r, p);
    return r;
}
__forceinline GPoint<float> Transform(const GMatrix2D &m, const GPoint<float> &p)
{
    GPoint<float> r;
    m.Transform(&r, p);
    return r;
}
struct Rect
{
    float x1, y1, x2, y2;
    __forceinline Rect(const Rect &r)
    {
        float y = r.y1, z = r.x2, w = r.y2;
        x1 = r.x1;
        y1 = y;
        x2 = z;
        y2 = w;
    }
};
struct FUN_009966E0_owner
{
    int *FUN_009966E0();
};
struct ObjectView : FUN_009966E0_owner
{
    void FUN_00991E80(const Rect &, int);
};
#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    double number;
    void FUN_00983360();
    double FUN_00983A20(int *);
};
#pragma pack(pop)
double FUN_00920140(double);
float FUN_00915B20(float);
struct GFxASCharacter
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual int *vfunction24();
    char pad4[0x44];
    GMatrix2D matrix;
    char pad60[0x24];
    int *unk84;
    char pad88[0x14];
    ObjectView *unk9C;
    char padA0[0x24];
    unsigned short unkC4;
    unsigned char vfunction61(int, Value *, char);
};
struct GFxEditTextCharacter : GFxASCharacter
{
    bool FUN_0092B910(int, Value *, char);
};
// Updates position or text bounds for an edit text property.
// FUNCTION: 0x0092B910
bool GFxEditTextCharacter::FUN_0092B910(int property, Value *value, char flag)
{
    __declspec(align(64)) int alignment;
    GMatrix2D m;
    switch (property)
    {
    case 0: {
        m.a = matrix.a;
        m.b = matrix.b;
        m.c = matrix.c;
        m.d = matrix.d;
        m.e = matrix.e;
        m.f = matrix.f;
        double n = FUN_00920140(value->FUN_00983A20(vfunction24()));
        GPoint<float> p;
        p.y = (float)n;
        p.x = (float)n;
        p = Inverse(m, p);
        const float *bounds = (float *)unk9C->FUN_009966E0();
        p.x -= bounds[0];
        p = Transform(m, p);
        Value v;
        v.number = FUN_00915B20(p.x);
        v.type = 3;
        if (GFxASCharacter::vfunction61(0, &v, 0))
        {
            if (unk84)
                unk84[0] = (int)(n > 0.0 ? n + 0.5 : n - 0.5);
            if (v.type >= 5)
                v.FUN_00983360();
            return true;
        }
        if (v.type >= 5)
            v.FUN_00983360();
        return false;
    }
    case 1: {
        double n = FUN_00920140(value->FUN_00983A20(vfunction24()));
        m.a = matrix.a;
        m.b = matrix.b;
        m.c = matrix.c;
        m.d = matrix.d;
        m.e = matrix.e;
        m.f = matrix.f;
        GPoint<float> p;
        p.x = 0.0f;
        p.y = (float)n;
        p = Inverse(m, p);
        const float *bounds = (float *)unk9C->FUN_009966E0();
        p.y -= bounds[1];
        p = Transform(m, p);
        Value v;
        v.number = FUN_00915B20(p.y);
        v.type = 3;
        if (GFxASCharacter::vfunction61(1, &v, 0))
        {
            if (unk84)
                unk84[1] = (int)(n > 0.0 ? n + 0.5 : n - 0.5);
            if (v.type >= 5)
                v.FUN_00983360();
            return true;
        }
        if (v.type >= 5)
            v.FUN_00983360();
        return false;
    }
    case 8: {
        float n = (float)FUN_00920140(value->FUN_00983A20(vfunction24()));
        Rect r = *(Rect *)unk9C->FUN_009966E0();
        r.x2 = r.x1 + n;
        unk9C->FUN_00991E80(r, 1);
        unkC4 |= 0x2000;
        return true;
    }
    case 9: {
        float n = (float)FUN_00920140(value->FUN_00983A20(vfunction24()));
        Rect r = *(Rect *)unk9C->FUN_009966E0();
        r.y2 = r.y1 + n;
        unk9C->FUN_00991E80(r, 1);
        unkC4 |= 0x2000;
        return true;
    }
    case 2:
    case 3:
    case 10:
        unkC4 |= 0x2000;
    default:
        return GFxASCharacter::vfunction61(property, value, flag) ? true : false;
    }
}
