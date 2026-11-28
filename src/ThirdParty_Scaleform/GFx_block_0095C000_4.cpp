
namespace GMemory
{
void __stdcall Free(void *);
}
struct GFxArrayData
{
    void *data;
    unsigned size, capacity;
    void FUN_0095CEE0(unsigned);
};
struct Obj
{
    int pad0[5];
    GFxArrayData unk14;
    int unk20;
};
Obj *__fastcall FUN_0095D1F0(Obj *);
struct GArrayData
{
    Obj *data;
    unsigned size, capacity;
    void FUN_00922BC0(unsigned);
    void FUN_0095D220(unsigned);
    __forceinline void ClearCapacity()
    {
        unsigned mode = capacity >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
            {
                if ((capacity & 0x3fffffff) > 0)
                    return;
            }
            if (mode & 1)
                return;
        }
        capacity &= 0xc0000000;
        if (data)
            GMemory::Free(data);
        data = 0;
    }
};
// Resizes the array, destroying removed elements and initializing new ones.

struct GRectF
{
    float Left, Top, Right, Bottom;
};

struct GFxMorphCharacterDef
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
    virtual void GetBoundsInto(GRectF *r);
    GRectF *GetBounds(GRectF *r);
};

template <class T> struct GPodVector
{
    unsigned size;
    unsigned unk04;
    T *data;

    __forceinline const T &operator[](unsigned index) const
    {
        return data[index];
    }
};

// The caller at 0x009613D0 also uses this decoder at +0x10 in its font.
struct FUN_0095E070_Data
{
    const GPodVector<unsigned char> *buffer;

    __forceinline unsigned readUnsigned(unsigned offset, unsigned *out) const
    {
        unsigned low = (*buffer)[offset];
        if (!(low & 1))
        {
            *out = low >> 1;
            return 1;
        }
        *out = ((*buffer)[offset + 1] << 7) | (low >> 1);
        return 2;
    }
};

// The four shorts are unpacked by 0x0095F220 and converted by 0x0095F310.
struct FUN_0095F310_Data
{
    FUN_0095E070_Data decoder;
    unsigned pos;
    short bounds[4];
    int moveX, moveY;
    unsigned pathsLeft;
    void FUN_0095E110();
    void FUN_0095F220(int);
    void FUN_0095F370(int);
};

// Reads the glyph bounds and contour count, then initializes the first contour.

// From src/ThirdParty_Scaleform/0x0095D220_FUN_0095D220.cpp
// FUNCTION: 0x0095D220
void GArrayData::FUN_0095D220(unsigned n)
{
    unsigned old = size;
    size = n;
    if (n < old)
    {
        for (unsigned i = n; i < old; ++i)
        {
            GFxArrayData *p = &data[i].unk14;
            p->FUN_0095CEE0(0);
            if (p->data)
                GMemory::Free(p->data);
        }
    }
    unsigned count = capacity & 0x3fffffff;
    if (!n)
        ClearCapacity();
    else if (size > count || size <= count / 2)
        FUN_00922BC0(size + size / 4);
    for (unsigned i = old; i < n; ++i)
    {
        Obj *p = data + i;
        if (p)
            FUN_0095D1F0(p);
    }
}

// From src/ThirdParty_Scaleform/0x0095F370_FUN_0095F370.cpp
// FUNCTION: 0x0095F370
void FUN_0095F310_Data::FUN_0095F370(int start)
{
    FUN_0095F220(start);
    pos += decoder.readUnsigned(pos, &pathsLeft);
    FUN_0095E110();
}
