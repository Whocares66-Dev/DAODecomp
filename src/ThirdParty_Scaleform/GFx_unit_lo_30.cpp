#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include <intrin.h>

float FUN_00915B20(float);
float FUN_00920110(float);
int FUN_00990C10(int);
struct GRectF
{
    float l, t, r, b;
    __forceinline float Width() const
    {
        return r - l;
    }
    __forceinline float Height() const
    {
        return b - t;
    }
};
struct GMatrix2D
{
    float M[2][3];
    __forceinline GMatrix2D(float a, float b, float c, float d, float e, float f)
    {
        M[0][0] = a;
        M[0][1] = b;
        M[0][2] = c;
        M[1][0] = d;
        M[1][1] = e;
        M[1][2] = f;
    }

    __forceinline GMatrix2D &operator=(const GMatrix2D &other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        return *this;
    }

    __forceinline void Scale(float x, float y)
    {
        M[0][0] *= x;
        M[0][1] *= x;
        M[0][2] *= x;
        M[1][0] *= y;
        for (int column = 1; column < 3; ++column)
            M[1][column] *= y;
    }

    __forceinline void Translate(float x, float y)
    {
        M[0][2] += x;
        M[1][2] += y;
    }
};

// The matched viewport setter at 0x00956A20 calls this on GFxMovieRoot.
// Matched definitions at 0x0091A9C0 and 0x0091BA30 establish this chain.
struct GFxMovieDataDef
{
    struct LoadTaskData
    {
        char pad0[0x2c];
        float l, t, r, b;
    };
    char pad0[0x1c];
    LoadTaskData *load;
};
struct GFxMovieDefImpl
{
    struct BindTaskData
    {
        char pad0[0x10];
        GFxMovieDataDef *data;
    };
    char pad0[0x1c];
    BindTaskData *bind;
};
struct GFxMovieRoot
{
    char pad0[0x28];
    GFxMovieDefImpl *movieDef;
    char pad2c[0x14];
    int x, y, w, h;
    char pad50[0x10];
    float scale, aspect;
    char pad68[4];
    float inv, sx, sy, tx, ty;
    int mode, align;
    float l, t, r, b;
    char pad98[0x10];
    GMatrix2D matrix;
    char padc0[0x90a];
    bool dirty;
    void FUN_0094FB80();
};
// Updates viewport bounds, scale and transform.
// From src/ThirdParty_Scaleform/0x0094FB80_FUN_0094FB80.cpp
// FUNCTION: 0x0094FB80
void GFxMovieRoot::FUN_0094FB80()
{
    GRectF old;
    old.l = l;
    old.t = t;
    old.r = r;
    old.b = b;
    float oldtx = tx, oldty = ty, oldsx = sx, oldsy = sy, oldinv = inv;
    GFxMovieDefImpl *current = movieDef;
    if (current)
    {
        GRectF viewport;
        int ix = x;
        viewport.l = FUN_00920110((float)ix);
        int iy = y;
        viewport.t = FUN_00920110((float)iy);
        viewport.r = FUN_00920110((float)(w + ix));
        viewport.b = FUN_00920110((float)(h + iy));
        float width = viewport.Width(), height = viewport.Height();
        GFxMovieDataDef::LoadTaskData *rect = current->bind->data->load;
        GRectF movie;
        movie.l = rect->l;
        movie.r = rect->r;
        float rw = movie.Width();
        movie.t = rect->t;
        movie.b = rect->b;
        float rh = movie.Height();
        float zero = 0.0f;
        switch (mode)
        {
        case 0: {
            float scaledw = aspect * width * scale;
            float scaledh = height * scale;
            switch (align)
            {
            case 0:
                l = (float)FUN_00990C10((int)FUN_00915B20(rw * 0.5 - scaledw * 0.5));
                t = (float)FUN_00990C10((int)FUN_00915B20(rh * 0.5 - scaledh * 0.5));
                break;
            case 5:
                l = 0.0f;
                t = 0.0f;
                break;
            case 1:
                l = (float)FUN_00990C10((int)FUN_00915B20(rw * 0.5 - scaledw * 0.5));
                t = 0.0f;
                break;
            case 6:
                l = rw - scaledw;
                t = 0.0f;
                break;
            case 7:
                l = zero;
                t = rh - scaledh;
                break;
            case 2:
                l = (float)FUN_00990C10((int)FUN_00915B20(rw * 0.5 - scaledw * 0.5));
                t = rh - scaledh;
                break;
            case 8:
                l = rw - scaledw;
                t = rh - scaledh;
                break;
            case 3:
                l = 0.0f;
                t = (float)FUN_00990C10((int)FUN_00915B20(rh * 0.5 - scaledh * 0.5));
                break;
            case 4:
                l = rw - scaledw;
                t = (float)FUN_00990C10((int)FUN_00915B20(rh * 0.5 - scaledh * 0.5));
                break;
            }
            r = scaledw + l;
            b = t + scaledh;
            tx = FUN_00915B20(l);
            ty = FUN_00915B20(t);
            sx = aspect * scale;
            sy = scale;
            break;
        }
        case 1:
        case 3: {
            float aw = aspect * width;
            if ((mode == 1 && aw / rw < height / rh) || (mode == 3 && aw / rw > height / rh))
            {
                float nh = rw * height / aw;
                l = 0.0f;
                t = rh * 0.5 - nh * 0.5;
                r = (volatile float &)l + rw;
                b = nh + (volatile float &)t;
                tx = 0.0f;
                ty = FUN_00915B20((volatile float &)t);
                sx = width != 0.0f ? rw / width : 0.0f;
                sy = sx / aspect;
            }
            else
            {
                float nw = aw * rh / height;
                l = rw * 0.5 - nw * 0.5;
                t = 0.0f;
                r = (volatile float &)l + nw;
                b = rh + (volatile float &)t;
                tx = FUN_00915B20((volatile float &)l);
                ty = 0.0f;
                sy = height != 0.0f ? rh / height : 0.0f;
                sx = sy * aspect;
            }
            break;
        }
        case 2:
            t = 0.0f;
            l = 0.0f;
            r = (volatile float &)l + rw;
            b = (volatile float &)t + rh;
            ty = 0.0f;
            tx = 0.0f;
            sx = width != 0.0f ? (float)((volatile float &)r - (volatile float &)l) / width : 0.0f;
            sy = height != 0.0f ? (float)((volatile float &)b - (volatile float &)t) / height : 0.0f;
            break;
        }
        float isx = 1.0f / sx, isy = 1.0f / sy;
        inv = isy < isx ? isx : isy;
    }
    else
    {
        tx = ty = 0.0f;
        sx = sy = 1.0f;
        inv = FUN_00915B20(20.0f);
    }
    matrix = GMatrix2D(1.0f, 0.0f, -l, 0.0f, 1.0f, -t);
    float xs = (float)w / (float)(r - l), ys = (float)h / (float)(this->b - t);
    matrix.Scale(xs, ys);
    matrix.Translate((float)x, (float)y);
    if (old.l != l || old.r != r || old.t != t || old.b != this->b || oldtx != tx || oldty != ty || oldsx != sx ||
        oldsy != sy || oldinv != inv)
        dirty = true;
}

template <class T> struct RefOps
{
    void(__fastcall *add)(T *);
    void(__fastcall *release)(T *, int);
};

// Character operations extend the verified reference-counted base.
class GFxASCharacter : public GRefCountBaseImpl
{
  public:
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual bool vfC8(GFxASCharacter *value, int flags);

    char pad10[0x14];
    int unk24;

    __forceinline RefOps<GFxASCharacter> *GetOps()
    {
        return reinterpret_cast<RefOps<GFxASCharacter> *>(pRefCountImpl);
    }
};

class Object
{
  public:
    virtual void vf0();
    int unk4;
    RefOps<Object> *ops;
    __forceinline RefOps<Object> *GetOps()
    {
        return ops;
    }

    GFxASCharacter *FUN_009AE890(void *, GFxASCharacter *, GFxASCharacter *, GFxASCharacter *);
};

struct Allocator
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual Object *vfC(int);
};

struct Result
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual int vf5C();
};

struct Ref
{
    int count;
    char flag;
};

void __cdecl FUN_009BF040(int, GFxASCharacter *, int);

class LookupData
{
  public:
    char pad0[0x10];
    Allocator allocator;
    char pad14[0xab0];
    Ref *unkAC4;
    GFxASCharacter *unkAC8;

    Result *FUN_0094E080(int key);
    void FUN_00951320(GFxASCharacter *value, GFxASCharacter *arg, int flags);
};

template <class T> static __forceinline void ReleaseIfPresent(T *ptr)
{
    if (ptr)
        ptr->GetOps()->release(ptr, 0);
}

// Lets the handler adjust the selection, then notifies listeners if the old
// object accepts the change.
// From src/ThirdParty_Scaleform/0x00951320_FUN_00951320.cpp
// FUNCTION: 0x00951320
void LookupData::FUN_00951320(GFxASCharacter *value, GFxASCharacter *arg, int flags)
{
    if (unkAC8 && !unkAC4->flag)
    {
        Ref *ref = unkAC4;
        if (ref && --ref->count == 0)
            GMemory::Free(ref);
        unkAC4 = 0;
        unkAC8 = 0;
    }

    GFxASCharacter *old = unkAC8;
    if (old)
    {
        old->GetOps()->add(old);
        old->GetOps()->add(old);
        old->GetOps()->release(old, 0);
    }
    if (old == value)
    {
        ReleaseIfPresent(old);
        return;
    }

    Object *handler = allocator.vfC(0x1a);
    if (handler)
    {
        value = handler->FUN_009AE890(this, old, value, arg);
        if (old == value)
        {
            handler->GetOps()->release(handler, 0);
            ReleaseIfPresent(old);
            return;
        }
    }
    if (old && old->unk24 && !old->vfC8(value, flags))
    {
        ReleaseIfPresent(handler);
        old->GetOps()->release(old, 0);
        return;
    }

    if (value)
        value->vfC4();
    Result *result = FUN_0094E080(0);
    FUN_009BF040(result->vf5C(), value, flags);

    ReleaseIfPresent(handler);
    ReleaseIfPresent(old);
}

struct Key
{
    int unk0, unk4, unk8, unkC;
    unsigned hash;
};
struct GASValue
{
    int unk0[3];
    void FUN_00980E50(const GASValue &);
    void FUN_00983480(const GASValue &);
};
struct Value
{
    GASValue first;
    GASValue second;
};
struct Bucket
{
    Value value;
    int unk18[3];
};
struct Buckets
{
    int unk0;
    unsigned mask;
    int unk8[2];
    Bucket entries[1];
};
struct Table;
struct FindResult
{
    Table *table;
    unsigned index;
};
struct Pair
{
    Key **key;
    const Value *value;
    __forceinline Pair(Key **k, const Value &v) : key(k), value(&v)
    {
    }
};
struct Table
{
    Buckets *buckets;
    FindResult FUN_0099CFC0(Key **key, bool fast);
    void FUN_0099CA40(const Pair &, unsigned);
    void FUN_0099DAC0(Key **key, const Value &value, bool fast);
};
__forceinline bool present(Table *t)
{
    if (!t || !t->buckets)
        return false;
    _ReadWriteBarrier();
    return true;
}
// Updates an existing entry or inserts a key and value.
// From src/ThirdParty_Scaleform/0x0099DAC0_FUN_0099DAC0.cpp
// FUNCTION: 0x0099DAC0
void Table::FUN_0099DAC0(Key **key, const Value &value, bool fast)
{
    {
        FindResult r = FUN_0099CFC0(key, fast);
        Table *table = r.table;
        if (present(table) && r.index <= table->buckets->mask)
        {
            Value &dst = table->buckets->entries[r.index].value;
            dst.first.FUN_00980E50(value.first);
            dst.second.FUN_00983480(value.second);
            return;
        }
    }
    unsigned hash = (*key)->hash;
    FUN_0099CA40(Pair(key, value), hash);
}
