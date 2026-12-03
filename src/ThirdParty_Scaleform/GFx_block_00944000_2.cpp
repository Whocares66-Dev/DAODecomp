// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
int __fastcall FUN_00944420(const char *value);

struct GFxFillSelectPath
{
    int pad[3];
    int a, b, c;
};

struct GFxFillSelectShape
{
    char pad[0x1c];
    int kind;
    char pad20[8];
    GFxFillSelectPath **value;
};

struct GFxFillSelector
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
    virtual char *f10(int *);
    char pad[0x28];
    unsigned char flags;
    int SelectSingleTexturedFill(GFxFillSelectShape *arg);
    __forceinline void Select(GFxFillSelectShape *&arg, int &result);
};

__forceinline void GFxFillSelector::Select(GFxFillSelectShape *&arg, int &result)
{
    GFxFillSelectPath *v = *arg->value;
    int b = v->b;
    int a = v->a;
    if ((a < 0) != (b < 0) && v->c < 0)
    {
        if (a < 0)
            a = b;
        arg = 0;
        char *data = f10((int *)&arg);
        if (a < (int)arg && !(char)FUN_00944420(data + a * 40))
        {
            result = -1;
            return;
        }
        result = a;
    }
}

// Selects a nonnegative fill index when a shape has a single textured fill path.
// From src/ThirdParty_Scaleform/0x009461D0_FUN_009461D0.cpp
// FUNCTION: 0x009461D0
int GFxFillSelector::SelectSingleTexturedFill(GFxFillSelectShape *arg)
{
    int result = -1;
    if ((flags & 0x40) && arg->kind == 1)
        Select(arg, result);
    return result;
}
