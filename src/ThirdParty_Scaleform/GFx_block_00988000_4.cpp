
int __cdecl _iswspace(unsigned int);
unsigned int __stdcall FUN_0090E7B0(char **);
struct Buffer
{
    void Append(const void *, unsigned int);
    void Write(unsigned int);
};
struct ParserState
{
    char *current;
    char *next;
    char *end;
    unsigned int character;
    bool entities;
    void FUN_00986310();
};
struct Parser
{
    int status;
    ParserState state;
    char *data;
    unsigned int capacity, used;
    bool whitespace;
    void FUN_00986F40();
    bool FUN_00988D80(char **, unsigned int *);
};
// Reads character data until the next markup delimiter.

namespace GMemory
{
void __stdcall Free(void *);
}
struct Callback;
struct CallbackVtable
{
    void *unk0;
    void(__fastcall *unk4)(Callback *, int);
};
struct Callback
{
    int unk0[2];
    CallbackVtable *unk8;
};
struct Array
{
    void *unk0;
    void FUN_00986B80(int);
};
struct Data
{
    int unk0[3];
    Callback *unkC;
    Array unk10;
};
struct Owner
{
    Data *unk0;
    Owner &FUN_0098B8D0(Owner &);
};
// Transfers ownership, releasing the previously held data.

struct CallbackObject;
struct CallbackTable
{
    void *unk0;
    void(__fastcall *release)(CallbackObject *, int);
};
struct CallbackObject
{
    int unk0, unk4;
    CallbackTable *unk8;
};
struct CallPtr
{
    CallbackObject *p;
    CallPtr() throw() : p(0)
    {
    }
    ~CallPtr() throw()
    {
        if (p)
            p->unk8->release(p, 0);
    }
};
class GFxTextFormat
{
  public:
    int unk0, unk4;
    CallbackTable *unk8;
    int unkC, unk10, unk14;
    CallPtr unk18;
    int unk1C, unk20;
    short unk24;
    unsigned short unk26;
    unsigned char unk28;
    union {
        unsigned short unk2A;
        struct
        {
            unsigned short padBits : 9;
            unsigned short flag : 1;
        };
    };
    GFxTextFormat(const GFxTextFormat &) throw();
    ~GFxTextFormat() throw();
};
struct GFxTextAllocator;
GFxTextAllocator *__fastcall FUN_00989E90(void *);
GFxTextFormat *__fastcall FUN_0098B7D0(void *, void *, GFxTextFormat *volatile);
// Updates the stored format, clearing its referenced object when present.

// From src/ThirdParty_Scaleform/0x0098B8D0_FUN_0098B8D0.cpp
// FUNCTION: 0x0098B8D0
Owner &Owner::FUN_0098B8D0(Owner &other)
{
    Data *p = unk0;
    if (p != other.unk0 && p)
    {
        p->unk10.FUN_00986B80(0);
        if (p->unk10.unk0)
            GMemory::Free(p->unk10.unk0);
        Callback *cb = p->unkC;
        if (cb)
            cb->unk8->unk4(cb, 0);
        GMemory::Free(p);
    }
    unk0 = other.unk0;
    other.unk0 = 0;
    return *this;
}
