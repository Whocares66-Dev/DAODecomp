#include <windows.h>
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory
{
void __stdcall Free(void *);
}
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
