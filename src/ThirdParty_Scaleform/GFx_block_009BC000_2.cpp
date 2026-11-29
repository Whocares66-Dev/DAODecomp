#include "gfx/GFxMouse.h"
#include <windows.h>

struct RefData
{
    unsigned size;
    int unk4;
    LONG refs;
    char text[1];
};
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type, pad1, pad2, pad3;
    RefObj *obj;
    int unk8, unkC;
    void FUN_00983360();
};
struct FUN_0090EF60
{
    RefData *data;
    int FUN_0090EF10(int, int *);
    int FUN_0090EF50(int *);
};
int **__fastcall FUN_0090F280(int **);
void __fastcall FUN_0090FC30(RefData **);
unsigned __fastcall FUN_0090EEA0(RefData **);
struct GString
{
    void FUN_0090F450(unsigned);
};
__forceinline void releaseData(RefData *p)
{
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
}
struct Context
{
    RefObj *FUN_009803E0(const char *, unsigned);
};
struct Buffer
{
    unsigned len;
    const char *text;
};
__forceinline Buffer getBuffer(RefData *data)
{
    Buffer b = {data->size & 0x7fffffff, data->text};
    return b;
}
template <class T> __forceinline RefObj *makeString(T *ctx, RefData *data)
{
    Buffer b = getBuffer(data);
    return ctx->context.FUN_009803E0(b.text, b.len);
}
struct Movie
{
    char pad[0x78];
    struct
    {
        char pad[0x23c];
        Context context;
    } *context;
};
struct Handler
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(Movie *, RefObj **, Value *, bool *);
};
// Parses ampersand-separated name and value pairs and passes them to a handler.

// Clears the result and dispatches a cursor type request.

// From src/ThirdParty_Scaleform/0x009BC620_FUN_009BC620.cpp
// FUNCTION: 0x009BC620
bool FUN_009BC620(Movie *movie, Handler *handler, FUN_0090EF60 *input)
{
    RefData *name;
    RefData *value;
    FUN_0090F280((int **)&name);
    FUN_0090F280((int **)&value);
    if ((input->data->size & 0x7fffffff) == 0)
    {
        releaseData(value);
        releaseData(name);
        return false;
    }
    bool readingName = true;
    int pos;
    unsigned ch = input->FUN_0090EF10(0, &pos);
    while (ch)
    {
        if (ch == 13)
            ch = 10;
        else if (ch == '&')
        {
            RefObj *v = makeString(movie->context, value);
            ++v->refs;
            Value val;
            val.type = 5;
            val.obj = v;
            ++v->refs;
            bool flag = false;
            RefObj *n = makeString(movie->context, name);
            ++n->refs;
            handler->f4(movie, &n, &val, &flag);
            {
                RefObj *q = n;
                q->refs--;
                if (q->refs == 0)
                    q->FUN_009802B0();
            }
            if (val.type >= 5)
                val.FUN_00983360();
            if (--v->refs == 0)
                v->FUN_009802B0();
            FUN_0090FC30(&name);
            FUN_0090FC30(&value);
            readingName = true;
            goto next;
        }
        if (readingName)
        {
            if (ch == '=')
                readingName = false;
            else
                ((GString *)&name)->FUN_0090F450(ch);
        }
        else
            ((GString *)&value)->FUN_0090F450(ch);
    next:
        ch = input->FUN_0090EF50(&pos);
    }
    if (FUN_0090EEA0(&name) > 0)
    {
        RefObj *v = makeString(movie->context, value);
        ++v->refs;
        Value val;
        val.type = 5;
        val.obj = v;
        ++v->refs;
        bool flag = false;
        RefObj *n = makeString(movie->context, name);
        ++n->refs;
        handler->f4(movie, &n, &val, &flag);
        {
            RefObj *q = n;
            q->refs--;
            if (q->refs == 0)
                q->FUN_009802B0();
        }
        if (val.type >= 5)
            val.FUN_00983360();
        if (--v->refs == 0)
            v->FUN_009802B0();
    }
    releaseData(value);
    releaseData(name);
    return true;
}

// From src/ThirdParty_Scaleform/0x009BF730_FUN_009BF730.cpp
// FUNCTION: 0x009BF730
void GASMouseCtorFunction::SetCursorType(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    GFxMovieRoot *root = fn.Env->GetMovieRoot();
    unsigned cursorType = 0;
    if (fn.NArgs > 0)
        cursorType = static_cast<unsigned>(fn.Arg(0).ToNumber(fn.Env));
    unsigned mouseIndex = 0;
    if (fn.NArgs >= 2)
        mouseIndex = static_cast<unsigned>(fn.Arg(1).ToNumber(fn.Env));
    if (!SetCursorType(root, mouseIndex, cursorType))
        fn.Env->LogScriptWarning("Warning: no user event handler interface is "
                                 "installed; Mouse.setCursorType failed.\n");
}
