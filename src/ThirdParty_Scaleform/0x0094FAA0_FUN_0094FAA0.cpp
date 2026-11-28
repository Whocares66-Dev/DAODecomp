template <class T> class GPoint
{
  public:
    T x, y;
    GPoint()
    {
    }
    GPoint(T a, T b) : x(a), y(b)
    {
    }
};
class GMatrix2D
{
  public:
    float M00, unk4, unk8, M10, unk10, unk14;
    void SetIdentity();
    GMatrix2D()
    {
    }
    GMatrix2D(const GMatrix2D &o)
    {
        *this = o;
    }
    GMatrix2D &operator=(const GMatrix2D &o)
    {
        M00 = o.M00;
        unk4 = o.unk4;
        unk8 = o.unk8;
        M10 = o.M10;
        unk10 = o.unk10;
        unk14 = o.unk14;
        return *this;
    }
    void TransformByInverse(GPoint<float> *out, const GPoint<float> &v) const;
};
struct Viewport
{
    char pad[0x918];
    GPoint<float> pos;
};
struct AnonymousThis
{
    void FUN_0097B040(GMatrix2D *);
};
struct NodeReal
{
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual Viewport *GetViewport();
    char pad[0x24 - 4];
    AnonymousThis *parent;
    char pad2[0x48 - 0x28];
    GMatrix2D matrix;
};
struct Holder
{
    NodeReal *node;
    bool flag;
    char pad[0x18 - 5];
    float dx, dy;
    void FUN_0094FAA0(bool b);
};

// Updates the flag and, when cleared, computes offsets from the
// inverse-transformed position.
// FUNCTION: 0x0094FAA0
void Holder::FUN_0094FAA0(bool b)
{
    flag = b;
    if (!b)
    {
        GMatrix2D m;
        m.SetIdentity();
        NodeReal *n = node;
        AnonymousThis *par = n->parent;
        if (par)
        {
            GMatrix2D t;
            t.SetIdentity();
            par->FUN_0097B040(&t);
            m = t;
        }
        Viewport *vp = n->GetViewport();
        const GPoint<float> &pos = vp->pos;
        GPoint<float> in(pos.x, pos.y), out;
        m.TransformByInverse(&out, in);
        GMatrix2D local(n->matrix);
        dx = local.unk8 - out.x;
        dy = local.unk14 - out.y;
    }
}
