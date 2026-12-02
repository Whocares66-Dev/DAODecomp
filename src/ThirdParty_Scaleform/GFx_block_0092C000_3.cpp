#include <stddef.h>
#include "GFxTextEditorKit.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <stdarg.h>

int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);

template <class T> struct GPoint
{
    T x, y;
    GPoint()
    {
    }
    GPoint(T a, T b) : x(a), y(b)
    {
    }
};
struct GMatrix2D
{
    float m[6];
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
struct Event
{
    int type;
    char pad[7];
    signed char index;
};
struct Node;
struct NodeOps
{
    void(__thiscall *first)(Node *);
    void(__fastcall *second)(Node *, int);
};
struct Node
{
    int unk0, unk4;
    NodeOps *ops;
};
struct State
{
    char pad[0x18];
    unsigned flags;
    char pad1[4];
    GPoint<float> point;
    char pad2[8];
};
struct Movie
{
    char pad[0x8f8];
    State states[4];
    State *FUN_0092A9B0(unsigned);
    void FUN_00956C00(unsigned, unsigned);
};
// Input methods not yet declared by the shared editor header.
struct EditorInput : GFxTextEditorKit
{
    void FUN_0099A240(float, float);
    void FUN_0099A1A0(float, float, unsigned);
    void FUN_00998770(float, float, unsigned);
};
__forceinline bool EditorHasFlag(const GFxTextEditorKit *editor)
{
    unsigned char f = editor->unk64 >> 5;
    return (f & 1) ? true : false;
}
struct Data10
{
    char pad[0x28];
    unsigned char flags;
};
struct Data
{
    char pad[0x10];
    Data10 *p;
    char pad2[0x108];
    GFxTextEditorKit *editor;
};
struct GFxEditTextCharacter
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual bool f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual Movie *f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27(Event *);
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    virtual void f59();
    virtual void f60();
    virtual void f61();
    virtual void f62();
    virtual void f63();
    virtual void f64();
    virtual void f65();
    virtual void f66();
    virtual void f67();
    virtual void f68();
    virtual void f69();
    virtual void f70();
    virtual void f71();
    virtual unsigned f72();
    char pad[0x98];
    Data *data;
    char pad2[0x24];
    unsigned short flags;
    char pad3[6];
    int *text;
    __forceinline bool HasFlag() const
    {
        unsigned char f = (unsigned char)(flags >> 1);
        return (f & 1) ? true : false;
    }
    __forceinline bool HasFlag5() const
    {
        unsigned char f = (unsigned char)(flags >> 5);
        return (f & 1) ? true : false;
    }
    void FUN_00925E10(unsigned, int, GPoint<float> *);
    bool FUN_0092BCE0(unsigned, void *, GPoint<float> *);
    void FUN_0092A9F0(bool);
    GMatrix2D *FUN_0092AB10(GMatrix2D *);
    void PropagateMouseEvent(Event *);
};
bool __fastcall FUN_00920A40(void *);
struct Helper
{
    Node **FUN_0092B7C0(Node **);
};
// Handles text editing input and forwards the event.

struct GFxLogTarget
{
    virtual void unk0();
    virtual void Log(int, const char *, va_list);
};
struct GFxLogState
{
    int unk0;
    GFxLogTarget *target;
    char unk8[2];
    char unkA;
    char unkB;
    const char *unkC;
};
int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
// Forwards a message, optionally prefixing it and removing its trailing
// newline.

// From src/ThirdParty_Scaleform/0x0092D8C0_FUN_0092D8C0.cpp
// FUNCTION: 0x0092D8C0
void GFxEditTextCharacter::PropagateMouseEvent(Event *arg)
{
    Node *focus;
    GPoint<float> p;
    GMatrix2D m;
    Movie *movie = f16();
    if (!movie)
        return;
    Event *event = *(Event *volatile *)&arg;
    unsigned index = event->index;
    State *state;
    if (index >= 4)
        state = 0;
    else
        state = &movie->states[index];
    ((Helper *)state)->FUN_0092B7C0((Node **)&arg);
    focus = *(Node *volatile *)&arg;
    if ((void *)focus != this)
    {
        if (text && *text && HasFlag() && (data->p->flags & 1))
        {
            FUN_00925E10(1, event->index, 0);
            FUN_00925E10(3, event->index, 0);
        }
        if (data->editor == 0)
            goto end;
        if (!EditorHasFlag(data->editor))
            goto end;
    }
    if (!f3())
    {
        if (focus)
            focus->ops->second(focus, 0);
        return;
    }
    switch (event->type)
    {
    case 0x20: {
        if (FUN_00920A40(this) && HasFlag() && (data->p->flags & 1))
        {
            unsigned i = event->index;
            State *s = movie->FUN_0092A9B0(i);
            *(int *)&p.x = 0;
            *(int *)&p.y = 0;
            if (FUN_0092BCE0(i, 0, &p) && text && *text && !(s->flags & 1))
                FUN_00925E10(1, event->index, &p);
            FUN_00925E10(1, event->index, 0);
        }
        if (data->editor)
        {
            State *s = movie->FUN_0092A9B0(event->index);
            FUN_0092AB10(&m);
            m.TransformByInverse(&p, GPoint<float>(s->point.x, s->point.y));
            static_cast<EditorInput *>(data->editor)->FUN_00998770(p.x, p.y, s->flags);
        }
        break;
    }
    case 0x10: {
        if (FUN_00920A40(this) && HasFlag() && (data->p->flags & 1))
        {
            unsigned i = event->index;
            State *s = movie->FUN_0092A9B0(i);
            *(int *)&p.x = 0;
            *(int *)&p.y = 0;
            if (FUN_0092BCE0(i, 0, &p) && text && *text && (s->flags & 1))
                FUN_00925E10(0, event->index, &p);
        }
        if (data->editor)
        {
            State *s = movie->FUN_0092A9B0(event->index);
            FUN_0092AB10(&m);
            m.TransformByInverse(&p, GPoint<float>(s->point.x, s->point.y));
            static_cast<EditorInput *>(data->editor)->FUN_0099A1A0(p.x, p.y, s->flags);
        }
        break;
    }
    case 8: {
        unsigned idx = event->index;
        if (idx >= 4)
            state = 0;
        else
            state = &movie->states[idx];
        if (data->editor)
        {
            FUN_0092AB10(&m);
            m.TransformByInverse(&p, GPoint<float>(state->point.x, state->point.y));
            static_cast<EditorInput *>(data->editor)->FUN_0099A240(p.x, p.y);
        }
        if (text && *text && HasFlag() && (data->p->flags & 1))
        {
            *(int *)&p.x = 0;
            *(int *)&p.y = 0;
            bool b = FUN_0092BCE0(event->index, 0, &p);
            if (b)
                FUN_00925E10((state->flags & 1) ? 0 : 2, event->index, &p);
            else
            {
                FUN_00925E10(1, event->index, 0);
                FUN_00925E10(3, event->index, 0);
            }
            FUN_0092A9F0(b);
            movie->FUN_00956C00(event->index, f72());
        }
        else if (HasFlag() && (data->p->flags & 1))
        {
            FUN_0092A9F0(FUN_0092BCE0(event->index, 0, 0));
            movie->FUN_00956C00(event->index, f72());
        }
        else if (HasFlag5())
        {
            FUN_00925E10(3, event->index, 0);
            flags &= ~32;
            movie->FUN_00956C00(event->index, f72());
        }
        break;
    }
    }
end:
    f27(event);
    if (arg)
        ((Node *)arg)->ops->second((Node *)arg, 0);
}

// From src/ThirdParty_Scaleform/0x0092FDD0_FUN_0092FDD0.cpp
// FUNCTION: 0x0092FDD0
void FUN_0092FDD0(char *state, const char *text, ...)
{
    char buffer[256];
    void *target = *(void **)(state + 4);
    if (target)
    {
        if (state[10])
        {
            strcpy_s(buffer, 256, text);
            if (buffer[strlen(buffer) - 1] == '\n')
                buffer[strlen(buffer) - 1] = 0;
            FUN_0090B0D0(buffer, 256, "%s : %s\n", buffer, *(char **)(state + 12));
            target = *(void **)(state + 4);
            (*(void(__thiscall **)(void *, int, const char *, void *))(*(char **)target + 4))(target, 32, buffer,
                                                                                              &text + 1);
        }
        else
        {
            (*(void(__thiscall **)(void *, int, const char *, void *))(*(char **)target + 4))(target, 32, text,
                                                                                              &text + 1);
        }
    }
}

// From src/ThirdParty_Scaleform/0x0092FED0_FUN_0092FED0.cpp
// FUNCTION: 0x0092FED0
void FUN_0092FED0(GFxLogState *state, const char *text, ...)
{
    char buffer[256];
    va_list args;
    va_start(args, text);
    if (state->target)
    {
        if (state->unkA)
        {
            strcpy_s(buffer, 256, text);
            if (buffer[strlen(buffer) - 1] == '\n')
                buffer[strlen(buffer) - 1] = 0;
            FUN_0090B0D0(buffer, 256, "%s : %s\n", buffer, state->unkC);
            state->target->Log(0x21, buffer, args);
        }
        else
            state->target->Log(0x21, text, args);
    }
    va_end(args);
}
