#include "gfx/GMemory.h"
#include <windows.h>
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct StringData
{
    int unk0, unk4;
    LONG refs;
    char text[1];
};
struct StringHolder
{
    StringData *p;
    void FUN_0090F610(const char *, unsigned);
    bool FUN_0091F8C0(const char *);
};
int **__fastcall FUN_0090F280(int **);
struct Token
{
    int unk0;
    const char *text;
    unsigned len;
};
struct Args
{
    int unk0;
    unsigned count;
};
template <class T> class TextStyleParserHandler
{
  public:
    void FUN_009A9190(void *, Args *);
    void FUN_009A9D20(void *, Args *);
    void FUN_009A9220(void *, Args *);
    void FUN_009A9330(void *, Args *);
    void FUN_009A9E10(void *, Args *);
    void FUN_009A9EF0(void *, Args *);
    void FUN_009A9FD0(void *, Args *);
    void FUN_009A93B0(void *, Args *);
    void FUN_009A9450(void *, Args *);
    void FUN_009A9500(void *, Args *);
    void FUN_009AA0B0(void *, Args *);
    void FUN_009AA230(void *, Args *);
    void FUN_009A95B0(void *, Args *);

    void FUN_009AA9E0(Token *, Args *, void *);
};
// Dispatches a parsed text style property to its handler.
// From src/ThirdParty_Scaleform/0x009AA9E0_FUN_009AA9E0.cpp
// FUNCTION: 0x009AA9E0
template <> void TextStyleParserHandler<char>::FUN_009AA9E0(Token *token, Args *args, void *out)
{
    StringHolder s;
    FUN_0090F280((int **)&s);
    s.FUN_0090F610(token->text, token->len);
    if (args->count < 1)
    {
        StringData *p = s.p;
        switch (InterlockedExchangeAdd(&p->refs, -1))
        {
        case 1:
            GMemory::Free(p);
        }
        return;
    }
    {
        if (!strcmp(s.p->text, "color"))
            FUN_009A9190(out, args);
        else if (s.FUN_0091F8C0("display"))
            FUN_009A9D20(out, args);
        else if (s.FUN_0091F8C0("font-family"))
            FUN_009A9220(out, args);
        else if (s.FUN_0091F8C0("font-size"))
            FUN_009A9330(out, args);
        else if (s.FUN_0091F8C0("font-style"))
            FUN_009A9E10(out, args);
        else if (s.FUN_0091F8C0("font-weight"))
            FUN_009A9EF0(out, args);
        else if (s.FUN_0091F8C0("kerning"))
            FUN_009A9FD0(out, args);
        else if (s.FUN_0091F8C0("letter-spacing"))
            FUN_009A93B0(out, args);
        else if (s.FUN_0091F8C0("margin-left"))
            FUN_009A9450(out, args);
        else if (s.FUN_0091F8C0("margin-right"))
            FUN_009A9500(out, args);
        else if (s.FUN_0091F8C0("text-align"))
            FUN_009AA0B0(out, args);
        else if (s.FUN_0091F8C0("text-decoration"))
            FUN_009AA230(out, args);
        else if (s.FUN_0091F8C0("text-indent"))
            FUN_009A95B0(out, args);
    }
    StringData *p = s.p;
    _ReadWriteBarrier();
    switch (InterlockedExchangeAdd(&p->refs, -1))
    {
    case 1:
        GMemory::Free(p);
    }
}

#include <windows.h>
#include <string.h>

#include <windows.h>
struct GValue
{
    int type;
    int pad;
    double number;
};
struct RefData;
struct GInterface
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
    virtual void f2c(const char *, GValue *, int);
};
struct GRef
{
    int a, b;
    LONG refs;
};
struct RefData
{
    GRef *p;
};
struct RCPtr
{
    int *p;
    void FUN_0090F6E0(const char *);
    void FUN_0090F880(const RefData &);
    void FUN_0090F970(const char *);
};
struct GData
{
    GInterface *iface;
    char pad[0x10];
    RefData name;
    char pad18[8];
    RCPtr text;
};
int **__fastcall FUN_0090F280(int **);
struct RefArg
{
    RefData *p;
};
bool __fastcall FUN_0094E4C0(int *, RefArg);
namespace _anon_2DF6E4B4
{
class LangBarLoader
{
    char pad[0x38];
    GData *data;

  public:
    void FUN_009AEFD0(int, int, const char *, int);
};
} // namespace _anon_2DF6E4B4
// Reports a language bar load error and updates the script state.
// From src/ThirdParty_Scaleform/0x009AEFD0_FUN_009AEFD0.cpp
// FUNCTION: 0x009AEFD0
void _anon_2DF6E4B4::LangBarLoader::FUN_009AEFD0(int a, int b, const char *message, int d)
{
    data->text.FUN_0090F6E0("Error in loading language bar from ");
    data->text.FUN_0090F880(data->name);
    if (data->iface)
    {
        RefData ref;
        FUN_0090F280((int **)&ref);
        RefArg arg = {&ref};
        FUN_0094E4C0((int *)data->iface, arg);
        data->text.FUN_0090F970(" at ");
        data->text.FUN_0090F880(ref);
        GValue value;
        value.number = -1.0;
        value.type = 3;
        data->iface->f2c("_global.gfx_ime_lang_bar_state", &value, 1);
        GRef *saved = ref.p;
        if (InterlockedExchangeAdd(&saved->refs, -1) - 1 == 0)
            GMemory::Free(saved);
    }
    data->text.FUN_0090F970(": ");
    data->text.FUN_0090F970(message);
}
