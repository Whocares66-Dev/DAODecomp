struct GFxVertexInterface
{
    virtual ~GFxVertexInterface();
    virtual void Set(char *, float, float, int);
    virtual void unk08();
    virtual void Get(char *, float *, float *);
    virtual void unk10();
    virtual void SetIndex(char *, int);
    virtual int GetOther(char *);
    virtual int GetIndex(char *);
};
struct Format
{
    int unk0, unk4;
    GFxVertexInterface *unk8;
};
struct Result
{
    char *unk0;
    GFxVertexInterface *unk4;
    __forceinline Result(char *p, GFxVertexInterface *f) : unk0(p), unk4(f)
    {
    }
    __forceinline void Set(float x, float y, int other, int value) const
    {
        GFxVertexInterface *f = unk4;
        char *p = unk0;
        f->Set(p, x, y, other);
        f->SetIndex(p, value);
    }
};
struct Array
{
    unsigned unk0, unk4;
    char *unk8;
    Format *unkC;
    Result FUN_009E3590();
    __forceinline Result At(int i)
    {
        return Result(unk8 + unkC->unk4 * i, unkC->unk8);
    }
};
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size, capacity;
    void Resize(unsigned);
};
typedef struct
{
    Array *unk0;
    GArrayDataBase<int> unk4;
    int FUN_009EC340(int, int);
} Anonymous;
// Finds or appends a vertex and links its index.
// FUNCTION: 0x009EC340
int Anonymous::FUN_009EC340(int index, int value)
{
    Result v = unk0->At(index);
    GArrayDataBase<int> &links = unk4;
    if (links.data[index] == -1)
    {
        links.data[index] = index;
        v.unk4->SetIndex(v.unk0, value);
        return index;
    }
    if (v.unk4->GetIndex(v.unk0) == value)
        return index;
    while (links.data[index] != index)
    {
        index = links.data[index];
        v = unk0->At(index);
        if (v.unk4->GetIndex(v.unk0) == value)
            return index;
    }
    v = unk0->At(index);
    int other = v.unk4->GetOther(v.unk0);
    float x, y;
    v.unk4->Get(v.unk0, &x, &y);
    links.data[index] = unk0->unk0;
    int result = unk0->unk0;
    unsigned n = links.size + 1;
    links.Resize(n);
    links.data[n - 1] = result;
    unk0->FUN_009E3590().Set(x, y, other, value);
    return result;
}
