#include "GFxSetBackgroundColor.h"

class GFxMovieRoot
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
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
    virtual void vf80(Color);
    __forceinline void SetColor(Color c)
    {
        vf80(c);
    }
    virtual void vf84();
    virtual float vf88();
    int pad4[(0xae8 - 4) / 4];
    unsigned char unkAE8;
};

// From src/ThirdParty_Scaleform/0x00911A00_FUN_00911A00.cpp
// FUNCTION: 0x00911A00
void __stdcall GFxSetBackgroundColor::FUN_00911A00(BackgroundState *state, int unused)
{
    FUN_00917220 *arena = &state->arena->arena;
    void *mem;
    if (arena->remaining >= 8)
    {
        mem = arena->current;
        arena->current += 8;
        arena->remaining -= 8;
    }
    else
    {
        mem = arena->FUN_00917640(8);
    }
    GFxSetBackgroundColor *command = mem ? new (mem) GFxSetBackgroundColor : 0;
    ((Color *)command)->FUN_00951620(state);
    GArrayDataBase<Color *> *array = &state->arrays[state->index];
    unsigned size = array->size + 1;
    array->Resize(size);
    array->data[size - 1] = (Color *)command;
}

// From src/ThirdParty_Scaleform/0x0094EF30_FUN_0094EF30.cpp
// FUNCTION: 0x0094EF30
void GFxSetBackgroundColor::NoOp_4(void *p)
{
    int *arg = (int *)p;
    int flag = ((volatile int *)arg)[0x6a];
    if (!flag)
    {
        GFxMovieRoot *p = ((GFxMovieRoot * (__thiscall *)(int *))(*(int **)arg)[16])(arg);
        if (!*(char *)((char *)p + 0xae8))
        {
            float alpha = (float)(p->vf88() * 255.0);
            ((unsigned char *)&color)[3] = (unsigned char)(int)(alpha + 0.5);
            p->SetColor(color);
            *(char *)((char *)p + 0xae8) = 1;
        }
    }
}
