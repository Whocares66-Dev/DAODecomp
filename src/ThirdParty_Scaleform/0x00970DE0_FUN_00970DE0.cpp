struct GMatrix2D
{
    float a, b, c, d, e, f;
    void SetIdentity();
    GMatrix2D &Prepend(const GMatrix2D &);
};
struct Rect
{
    float x1, y1, x2, y2;
};
class GFxButtonCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual Rect *GetBounds(Rect *, const GMatrix2D &);
    char pad[0x44];
    GMatrix2D matrix;
    char pad60[0x40];
    GFxButtonCharacter **unkA0;
    Rect *FUN_00970DE0(Rect *, const GMatrix2D &, int);
};
// Calculates the bounds of a button character's indexed child.
// FUNCTION: 0x00970DE0
Rect *GFxButtonCharacter::FUN_00970DE0(Rect *out, const GMatrix2D &m, int index)
{
    out->x1 = 0.0f;
    out->y1 = 0.0f;
    out->x2 = 0.0f;
    out->y2 = 0.0f;
    GMatrix2D local;
    local.SetIdentity();
    if (unkA0[index])
    {
        local.a = m.a;
        local.b = m.b;
        local.c = m.c;
        local.d = m.d;
        local.e = m.e;
        local.f = m.f;
        local.Prepend(unkA0[index]->matrix);
        Rect tmp;
        Rect *r = unkA0[index]->GetBounds(&tmp, local);
        out->x1 = r->x1;
        out->y1 = r->y1;
        out->x2 = r->x2;
        out->y2 = r->y2;
    }
    return out;
}
