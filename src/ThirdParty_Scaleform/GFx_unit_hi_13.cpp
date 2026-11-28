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
// From src/ThirdParty_Scaleform/0x009AAC10_FUN_009AAC10.cpp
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

#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct RefData
{
    int a, b;
    volatile LONG refs;
};
int **__fastcall FUN_0090F280(int **);
struct RefOutput
{
    RefData **ptr;
};
bool __fastcall FUN_0094E4C0(int *, RefOutput);
struct RCPtr
{
    int value;
    void FUN_0090F6E0(const char *);
    void FUN_0090F880(void *);
    void FUN_0090F970(const char *);
};
struct Value
{
    int type;
    int pad;
    double number;
};
struct Movie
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
    virtual void SetVariable(const char *, Value *, int);
};
struct Data
{
    Movie *movie;
    char pad[12];
    RCPtr path;
    char pad14[8];
    RCPtr message;
};
namespace _anon_2DF6E4B4
{
struct StatusWindowLoader
{
    char pad[0x38];
    Data *data;
    void FUN_009AECB0(int, int, const char *, int);
};
} // namespace _anon_2DF6E4B4
// Reports an error while loading the status window.
// From src/ThirdParty_Scaleform/0x009AECB0_FUN_009AECB0.cpp
// FUNCTION: 0x009AECB0
void _anon_2DF6E4B4::StatusWindowLoader::FUN_009AECB0(int a, int b, const char *text, int d)
{
    data->message.FUN_0090F6E0("Error in loading status window from ");
    data->message.FUN_0090F880(&data->path);
    if (data->movie)
    {
        RefData *ref;
        FUN_0090F280((int **)&ref);
        RefOutput output = {&ref};
        FUN_0094E4C0((int *)data->movie, output);
        data->message.FUN_0090F970(" at ");
        data->message.FUN_0090F880(&ref);
        Value value;
        value.number = -1.0;
        value.type = 3;
        data->movie->SetVariable("_global.gfx_ime_status_window_state", &value, 1);
        RefData *saved = ref;
        if (InterlockedExchangeAdd(&saved->refs, -1) - 1 == 0)
            GMemory::Free(saved);
    }
    data->message.FUN_0090F970(": ");
    data->message.FUN_0090F970(text);
}

namespace GMemory
{
void __stdcall Free(void *);
}
struct Handler;
struct HandlerVTable
{
    void *slots[16];
    void(__thiscall *release)(Handler *, void *, int);
};
struct Handler
{
    HandlerVTable *vtable;
};
struct State
{
    int unk0, unk4, unk8, unkC, unk10;
    void *unk14;
    unsigned unk18, unk1C;
    Handler *unk20;
    int unk24;
};
__forceinline void clearPair(Handler **p)
{
    p[0] = 0;
    p[1] = 0;
}
// Clears the state and releases its associated storage.
// From src/ThirdParty_Scaleform/0x009D1AE0_FUN_009D1AE0.cpp
// FUNCTION: 0x009D1AE0
void __fastcall FUN_009D1AE0(State *p)
{
    if (p->unk20)
        p->unk20->vtable->release(p->unk20, &p->unk20, 2);
    clearPair(&p->unk20);
    unsigned v = p->unk1C;
    p->unk18 = 0;
    unsigned flags = v >> 30;
    if (!flags || (!((unsigned char)(flags >> 1) & 1) || (v & 0x3fffffff) <= 0) && !(flags & 1))
    {
        p->unk1C = v & 0xc0000000;
        if (p->unk14)
            GMemory::Free(p->unk14);
        p->unk14 = 0;
    }
    p->unk0 = 0;
    p->unk10 = 0;
    p->unk4 = -1;
    p->unk8 = -1;
    p->unkC = -1;
}

class GNewOverrideBase
{
};
struct GRendererNode
{
    GRendererNode *unk0;
    GRendererNode *unk4;
};
class GTexture : public GNewOverrideBase
{
  public:
    virtual ~GTexture()
    {
    }
    virtual bool InitDynamicTexture(int, int, int, int, int, int) = 0;
    virtual bool InitTexture(void *, int, int) = 0;
    virtual bool InitTextureFromFile(char *, int, int) = 0;
    virtual void Update(int, int, void *, void *) = 0;
    virtual void vf14() = 0;
    virtual void isValid() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    int unk4;
    GRendererNode node;
};
template <class T> class GArrayDataBase
{
  public:
    void Clear();
};
namespace GMemory
{
void __stdcall Free(void *);
}
class GTextureImplNode : public GTexture
{
  public:
    virtual ~GTextureImplNode();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    void *unk10;
    char unk14;
    GArrayDataBase<void> *unk18;
};
// From src/ThirdParty_Scaleform/0x00A278A0_GTextureImplNode_GTextureImplNode.cpp
// FUNCTION: 0x00A278A0
GTextureImplNode::~GTextureImplNode()
{
    GArrayDataBase<void> *p = unk18;
    if (p && unk14)
    {
        p->Clear();
        GMemory::Free(p);
    }
    if (node.unk4)
    {
        GRendererNode *prev = (GRendererNode *volatile &)node.unk0;
        prev->unk4 = (GRendererNode *volatile &)node.unk4;
        node.unk4->unk0 = node.unk0;
        node.unk0 = 0;
        node.unk4 = 0;
    }
}
