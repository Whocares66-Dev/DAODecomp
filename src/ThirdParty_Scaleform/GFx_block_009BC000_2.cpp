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
struct GMemory
{
    static void __stdcall Free(void *);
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

template <class T, class E> class GASPrototype
{
  public:
    GASPrototype(int *, int, int);
    int pad[3];
};
class GASSelection;
class GASEnvironment;
extern int DAT_00B52C20;
class GASSelectionProto : public GASPrototype<GASSelection, GASEnvironment>
{
  public:
    static int vftable;
    static int vftable_at_10;
    GASSelectionProto(int *, int, int);
    void FUN_009AC430(int *, int *, int);
};

struct State
{
    char pad0[4];
    char *result;
    char pad8[16];
    char *context;
    int count;
};
void __fastcall FUN_00983360(char *);
int __fastcall FUN_00930D10(char *);
char *__fastcall FUN_00983430(State *, void *, unsigned);
double __fastcall FUN_00983A20(char *, void *, char *);
char __cdecl FUN_009BF6E0(int, unsigned, unsigned);
void __cdecl FUN_00933510(char *, const char *);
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
void FUN_009BF730(State *p)
{
    char *result = p->result;
    FUN_00983360(result);
    *result = 0;
    int handler = FUN_00930D10(p->context);
    unsigned a = 0;
    if (p->count > 0)
        a = (unsigned)((double(__thiscall *)(char *, char *))FUN_00983A20)(
            ((char *(__thiscall *)(State *, unsigned))FUN_00983430)(p, 0), p->context);
    unsigned b = 0;
    if (p->count >= 2)
        b = (unsigned)((double(__thiscall *)(char *, char *))FUN_00983A20)(
            ((char *(__thiscall *)(State *, unsigned))FUN_00983430)(p, 1), p->context);
    if (!FUN_009BF6E0(handler, b, a))
        FUN_00933510(p->context, "Warning: no user event handler interface is "
                                 "installed; Mouse.setCursorType failed.\n");
}
