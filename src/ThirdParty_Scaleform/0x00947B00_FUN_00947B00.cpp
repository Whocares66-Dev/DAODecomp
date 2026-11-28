#include <string.h>
struct ScaleformObject
{
    int pad[5];
    int key[3];
    signed char stateWord;
    char padA, padB, padC;
    int rest[21];
    ScaleformObject(void *);
};
struct Data
{
    char pad[32];
    unsigned char state;
};
struct Context
{
    __forceinline int IsEdge() const
    {
        if (data->state == 1)
            return false;
        if ((data->state & 0x80) == 0)
            return false;
        return true;
    }
    Data *data;
    int index;
    Context *FUN_00946A50(ScaleformObject *);
    void FUN_009459B0(int *);
    int FUN_00947680();
    void FUN_00945810(float *, float *);
};
struct FUN_00947B00_Object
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
    virtual void v16();
    virtual void v17();
    virtual void v18(int *, int *);
    bool FUN_00947B00(FUN_00947B00_Object *);
};
// Compares two objects and their sequence of geometry records.
// FUNCTION: 0x00947B00
bool FUN_00947B00_Object::FUN_00947B00(FUN_00947B00_Object *other)
{
    int a = 0, b = 0;
    v18(&a, &b);
    int c = 0, d = 0;
    other->v18(&c, &d);
    if (a != c || b != d)
        return false;
    ScaleformObject x(this), y(other);
    while (x.stateWord != 1)
    {
        if (y.stateWord == 1)
            return false;
        int k[3] = {x.key[0], x.key[1], x.key[2]};
        int l[3] = {y.key[0], y.key[1], y.key[2]};
        if (memcmp(k, l, 12))
            return false;
        Context q, p;
        p.FUN_00946A50(&x);
        q.FUN_00946A50(&y);
        float a1, a2, b1, b2;
        p.FUN_00945810(&a1, &a2);
        q.FUN_00945810(&b1, &b2);
        if (a1 != b1 || a2 != b2)
            return false;
        if (p.FUN_00947680() != q.FUN_00947680())
            return false;
        while (p.IsEdge())
        {
            if (!q.IsEdge())
                return false;
            struct Block
            {
                int a, b, c, d, e;
            };
            Block mm, nn;
            p.FUN_009459B0(&mm.a);
            q.FUN_009459B0(&nn.a);
            if (mm.e != nn.e || memcmp(&mm, &nn, mm.e * 4))
                return false;
        }
    }
    return true;
}
