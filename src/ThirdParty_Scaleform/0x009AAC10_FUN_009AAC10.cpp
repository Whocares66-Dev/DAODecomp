#include <windows.h>
#include <string.h>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory
{
void __stdcall Free(void *) throw();
}
int **__fastcall FUN_0090F280(int **) throw();
struct StringData
{
    int unk0, unk4;
    long refs;
    char text[1];
    __forceinline void Release()
    {
        if (InterlockedExchangeAdd(&refs, -1) - 1 == 0)
            GMemory::Free(this);
    }
};
struct StringHolder
{
    StringData *data;
    StringHolder() throw()
    {
        FUN_0090F280((int **)&data);
    }
    void FUN_0090F560(const wchar_t *, unsigned) throw();
    bool FUN_0091F8C0(const char *) throw();
    __forceinline void Release() throw()
    {
        StringData *p = data;
        switch (InterlockedExchangeAdd(&p->refs, -1))
        {
        case 1:
            GMemory::Free(p);
        }
    }
};
struct Entry
{
    int type;
    wchar_t *text;
    unsigned kind;
};
struct Args
{
    Entry *entries;
    unsigned count;
};
struct Input
{
    int unk0;
    wchar_t *text;
    unsigned len;
};
struct Items;
template <class T> class TextStyleParserHandler
{
  public:
    void FUN_009A9650(Items *, Args *) throw();
    void FUN_009AA310(Items *, Args *) throw();
    void FUN_009A96E0(Items *, Args *) throw();
    void FUN_009A97F0(Items *, Args *) throw();
    void FUN_009AA400(Items *, Args *) throw();
    void FUN_009AA4E0(Items *, Args *) throw();
    void FUN_009AA5C0(Items *, Args *) throw();
    void FUN_009A9870(Items *, Args *) throw();
    void FUN_009A9910(Items *, Args *) throw();
    void FUN_009A99C0(Items *, Args *) throw();
    void FUN_009AA6A0(Items *, Args *) throw();
    void FUN_009AA820(Items *, Args *) throw();
    void FUN_009A9A70(Items *, Args *) throw();
    void FUN_009AAC10(Input *, Args *, Items *);
};
// Parses a text style property and applies its value.
// FUNCTION: 0x009AAC10
template <> void TextStyleParserHandler<wchar_t>::FUN_009AAC10(Input *input, Args *args, Items *items)
{
    StringHolder name;
    name.FUN_0090F560(input->text, input->len);
    if (args->count < 1)
    {
        StringData *p = name.data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
        return;
    }
    if (!strcmp(name.data->text, "color"))
        FUN_009A9650(items, args);
    else if (name.FUN_0091F8C0("display"))
        FUN_009AA310(items, args);
    else if (name.FUN_0091F8C0("font-family"))
        FUN_009A96E0(items, args);
    else if (name.FUN_0091F8C0("font-size"))
        FUN_009A97F0(items, args);
    else if (name.FUN_0091F8C0("font-style"))
        FUN_009AA400(items, args);
    else if (name.FUN_0091F8C0("font-weight"))
        FUN_009AA4E0(items, args);
    else if (name.FUN_0091F8C0("kerning"))
        FUN_009AA5C0(items, args);
    else if (name.FUN_0091F8C0("letter-spacing"))
        FUN_009A9870(items, args);
    else if (name.FUN_0091F8C0("margin-left"))
        FUN_009A9910(items, args);
    else if (name.FUN_0091F8C0("margin-right"))
        FUN_009A99C0(items, args);
    else if (name.FUN_0091F8C0("text-align"))
        FUN_009AA6A0(items, args);
    else if (name.FUN_0091F8C0("text-decoration"))
        FUN_009AA820(items, args);
    else if (name.FUN_0091F8C0("text-indent"))
        FUN_009A9A70(items, args);
    ((StringData *volatile &)name.data)->Release();
}
