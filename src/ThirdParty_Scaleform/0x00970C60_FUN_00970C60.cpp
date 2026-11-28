template <class T> struct GPoint
{
    T x, y;
};
struct GMatrix2D
{
    float m[6];
    void SetIdentity();
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
struct GRect
{
    float x1, y1, x2, y2;
};
struct Record
{
    char pad[0x38];
    int unk38;
    char pad3c[8];
    unsigned char unk44;
    char pad45[3];
};
struct Data
{
    char pad[0x14];
    Record *unk14;
    unsigned unk18;
};
class GFxButtonCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual GRect *v10(GRect *, GMatrix2D *);
    virtual void v11();
    virtual bool v12(GPoint<float> *, unsigned);
    char pad4[0x44];
    GMatrix2D matrix;
    char pad60[10];
    unsigned char unk6A;
    char pad6b[0x21];
    unsigned short unk8C;
    char pad8e[10];
    Data *unk98;
    char pad9c[4];
    GFxButtonCharacter **unkA0;
    bool FUN_00970C60(GPoint<float> *point, unsigned flags);
};
// Tests a point against button bounds and its active children.
// FUNCTION: 0x00970C60
bool GFxButtonCharacter::FUN_00970C60(GPoint<float> *point, unsigned flags)
{
    do
    {
        if ((unsigned char)(unk8C >> 11) & 1)
            break;
        unsigned char test = flags & 2;
        if (test && !v3())
            break;
        __declspec(align(8)) GMatrix2D m;
        union {
            GRect rect;
            GPoint<float> p;
        } local;
        if (!(unk6A & 1))
        {
            m.SetIdentity();
            GRect *r = v10(&local.rect, &m);
            if (!(point->x <= r->x2 && point->x >= r->x1 && point->y <= r->y2 && point->y >= r->y1))
                break;
            if (!(flags & 1))
                return true;
        }
        for (unsigned i = 0; i < unk98->unk18; ++i)
        {
            Record *rec = &unk98->unk14[i];
            if (rec->unk38 != 0x40000 && (rec->unk44 & 1))
            {
                GFxButtonCharacter *child = unkA0[i];
                if (child && (!test || child->v3()))
                {
                    for (int j = 0; j < 6; ++j)
                        m.m[j] = child->matrix.m[j];

                    m.TransformByInverse(&local.p, *point);
                    if (child->v12(&local.p, flags))
                        return true;
                }
            }
        }
    } while (false);
    return false;
}
