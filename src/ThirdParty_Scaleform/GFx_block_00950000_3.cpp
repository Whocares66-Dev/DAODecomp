#include "GFxLoader.h" // the loader layer: GFxSharedState, GFxLog

typedef void(__fastcall *GFxLogReleaseProc)(GFxLog *, int);
struct GFxLabelLookup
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
    virtual bool Find(const char *, int *, int);
};
struct GFxMovieDef
{
    char pad[0x10];
    GFxLabelLookup *lookup;
};
struct GFxMovieImpl
{
    char pad[0x1c];
    GFxMovieDef *def;
};
void FUN_0094F110(void *, const char *, ...);
struct GFxMovieRoot
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void GotoFrame(int);
    char pad[0xc];
    GFxSharedState state;
    char pad2[0x10];
    int unk24;
    GFxMovieImpl *unk28;
    bool FUN_009509E0(const char *, int);
};
// Finds a labeled frame and seeks to it, or logs an unknown label.

struct Object;

struct Ops
{
    void(__fastcall *add)(Object *);
    void(__fastcall *release)(Object *, int);
};

struct Object
{
    int unk0, unk4;
    Ops *unk8;
    int pad[29];
    int unk80;
};

struct Array
{
    Object **data;
    int count;
};

void FUN_0094F180(Object **a, Object **b);

__forceinline void SwapReferences(Object **a, Object **b)
{
    if (*a)
        (*a)->unk8->add(*a);
    Object *saved = *a;

    if (*b)
        (*b)->unk8->add(*b);
    if (*a)
        (*a)->unk8->release(*a, 0);
    *a = *b;

    if (saved)
        saved->unk8->add(saved);
    if (*b)
        (*b)->unk8->release(*b, 0);
    *b = saved;

    if (saved)
        saved->unk8->release(saved, 0);
}

__forceinline bool KeyLess(Object *a, Object *b)
{
    int rightKey = b->unk80;
    return a->unk80 < rightKey;
}

// Sorts reference-counted objects by their signed key, using insertion sort for
// small partitions.

struct Flag
{
    bool value;
    Flag() : value(false)
    {
    }
    Flag(const Flag &x) : value(x.value)
    {
    }
};
struct Result
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c();
    virtual void f90();
    virtual void f94();
    virtual void f98();
    virtual void f9c();
    virtual void fa0();
    virtual void fa4();
    virtual void fa8();
    virtual void fac();
    virtual void fb0();
    virtual void fb4();
    virtual void fb8();
    virtual void fbc(void *, bool *, Flag);
};
struct Entry
{
    int unk0;
    Result *result;
};
extern unsigned char DAT_00C3FB00, DAT_00C3FB01;
void FUN_00951960(void *, int, int);
void FUN_00951CA0(void *, int, int);
class ScaleformTarget
{
    char pad0[0x18];
    Entry *unk18;
    int unk1C;
    char pad20[0xa95];
    bool unkAB5;
    char padAB6[2];
    char unkAB8[0x14];
    volatile int unkACC;

  public:
    Result *FUN_0094EB00();
    void FUN_00952740();
};
// Updates the state at +0xab8 using the selected target or target list.

// From src/ThirdParty_Scaleform/0x00951960_FUN_00951960.cpp
// FUNCTION: 0x00951960
void FUN_00951960(Array *array, int, int end)
{
    if (!end)
        end = array->count;
    if (end < 2)
        return;

    int pending[80];
    int *top = pending;
    int first = 0;
    int left, right;

    for (;;)
    {
        if (end - first > 9)
        {
            FUN_0094F180(&array->data[first], &array->data[first + (end - first) / 2]);

            left = first + 1;
            right = end - 1;
            if (KeyLess(array->data[right], array->data[left]))
                FUN_0094F180(&array->data[right], &array->data[left]);
            if (KeyLess(array->data[first], array->data[left]))
                FUN_0094F180(&array->data[first], &array->data[left]);
            if (array->data[right]->unk80 < array->data[first]->unk80)
                FUN_0094F180(&array->data[right], &array->data[first]);

            for (;;)
            {
                int pivotKey = array->data[first]->unk80;
                do
                {
                    ++left;
                } while (array->data[left]->unk80 < pivotKey);
                do
                {
                    --right;
                } while (pivotKey < array->data[right]->unk80);
                if (left > right)
                    break;
                SwapReferences(&array->data[left], &array->data[right]);
            }
            FUN_0094F180(&array->data[first], &array->data[right]);

            // Save the larger partition and sort the smaller one next.
            if (right - first > end - left)
            {
                top[0] = first;
                top[1] = right;
                first = left;
            }
            else
            {
                top[0] = left;
                top[1] = end;
                end = right;
            }
            top += 2;
            continue;
        }

        for (right = first, left = right++; right < end; left = right++)
        {
            while (KeyLess(array->data[left + 1], array->data[left]))
            {
                SwapReferences(&array->data[left + 1], &array->data[left]);
                if (left == first)
                    break;
                --left;
            }
        }

        if (top <= pending)
            return;
        top -= 2;
        first = top[0];
        end = top[1];
    }
}

// From src/ThirdParty_Scaleform/0x00952740_FUN_00952740.cpp
// FUNCTION: 0x00952740
void ScaleformTarget::FUN_00952740()
{
    if (unkAB5)
        return;
    bool found = false;
    Result *result;
    if (unkACC && (result = FUN_0094EB00()) != 0)
    {
        result->fbc(unkAB8, &found, Flag());
    }
    else
    {
        for (int i = unk1C; i > 0; --i)
        {
            Result *item = unk18[i - 1].result;
            item->fbc(unkAB8, &found, Flag());
        }
    }
    if (found)
        FUN_00951960(unkAB8, DAT_00C3FB01, 0);
    else
        FUN_00951CA0(unkAB8, DAT_00C3FB00, 0);
    unkAB5 = true;
}
