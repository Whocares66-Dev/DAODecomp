#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "CSSHandler.h"         // verified class header (tools/adopt.py)

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}

struct Input
{
    char pad0[0x78];
    int unk78;
};

struct RefVTable
{
    void(__thiscall *addRef)(void *);
    void(__fastcall *release)(void *, int);
};

template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int unk4;
    RefVTable *unk8;
    int unkC;
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    int pad2[6];
};

class GASRectangleObject : public GASObject
{
  public:
    inline void *operator new(unsigned int size) throw()
    {
        void *p = GMemory::Alloc(size);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((int *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    GASRectangleObject(Input *input) throw();
    void FUN_009A6040(void *a, void *b) throw();
};

struct Value
{
    unsigned char type;
    unsigned char p1, p2, p3;
    int unk4;
    int unk8;
    int unkC;
    void FUN_00983360() throw();
    void FUN_00983480(const Value *src) throw();
};

struct GASValueEx : GASValue
{
    void FUN_00984200(GASRectangleObject *obj);
};

struct State
{
    int unk0;
    GASValueEx *unk4;
    GASObjectInterface *unk8;
    int unkC;
    int unk10;
    int unk14;
    Input *unk18;
    int unk1C;
    Value *FUN_00983430(unsigned int offset) throw();
};

__forceinline unsigned int ReadCharacter(const unsigned short *p)
{
    return *p;
}
extern "C" int __cdecl _iswspace(unsigned int);
extern "C" int __cdecl iswalpha(unsigned int);
extern "C" int __cdecl iswalnum(unsigned int);
extern "C" int __cdecl iswxdigit(unsigned int);
extern "C" int __cdecl isdigit(int);
struct Token
{
    int type;
    const unsigned short *start;
    unsigned length;
    Token(int t, const unsigned short *p = 0, unsigned n = 0) : start(p), length(n), type(t)
    {
    }
};
struct Lexer
{
    unsigned short *begin, *end;
    Token current;
    unsigned line, column, unk1C, unk20;
    __forceinline const unsigned short *Advance()
    {
        begin += current.length;
        line += unk1C;
        column += unk20;
        current.start = begin;
        current.length = 1;
        unk1C = 0;
        unk20 = 0;
        return begin;
    }
    Token FUN_009A8DB0();
};
// Reads the next token from a wide-character stylesheet.

struct Obj
{
    void FUN_009A0E80(unsigned char);
};
struct List
{
    Obj **data;
    unsigned size;
};
struct Entry
{
    int type;
    const char *text;
    unsigned length;
};
struct Entries
{
    Entry *data;
    unsigned size;
};
int FUN_00985740(const char *, const char *, int);
// Applies normal or italic styling to each object according to the supplied
// entry.

// Parses a text/CSS style string with a TextStyleParserHandler and returns the
// parser's result.
namespace GMemory
{
void __stdcall Free(void *ptr) throw();
}
template <class T> struct GArrayDataBase
{
    T *Data;
    int Size;
    int Policy;
    void Clear() throw();
    ~GArrayDataBase() throw()
    {
        Clear();
    }
};

template <class C> struct TextStyleParserHandler : CSSHandler<C>
{
    void *owner;
    TextStyleParserHandler(void *o) : owner(o)
    {
    }
    virtual ~TextStyleParserHandler() throw()
    {
    }
    virtual void OnSelector(Token *, GArrayDataBase<GFxTextFormat *> *);
    virtual void OnEndRule(GArrayDataBase<GFxTextFormat *> *);
    virtual void OnDeclaration(Token *, GArrayDataBase<Token> *, GArrayDataBase<GFxTextFormat *> *);
};

struct GArrayBuf
{
    void *ptr;
    int a;
    int b;
    GArrayBuf() : ptr(0), a(0), b(0)
    {
    }
    ~GArrayBuf() throw()
    {
        FUN_009A9BA0(0);
        if (ptr)
            GMemory::Free(ptr);
    }
    void FUN_009A9BA0(int x) throw();
};

struct StyleParser
{
    int unk0, unk4, unk8, unkC, unk10, unk14;
    GArrayBuf buf;
    bool f0, f1;
    int spare0, spare1;
    StyleParser() : unk0(11), unk4(0), unk8(0), unkC(11), unk10(0), unk14(0), f0(false), f1(false)
    {
    }
    char FUN_009AAFA0(int a, int b, CSSHandler<char> *h, GArrayDataBase<GFxTextFormat *> *arr) throw();
};

namespace GMemory
{
void __stdcall Free(void *ptr) throw();
}

// From src/ThirdParty_Scaleform/0x009A8030_FUN_009A8030.cpp
// FUNCTION: 0x009A8030
void FUN_009A8030(State *p)
{
    GASRectangleObject *rect;
    if (!p->unk8 || ((int(__thiscall *)(GASObjectInterface *))(*(void ***)p->unk8)[2])(p->unk8) != 0x11 ||
        ((bool(__thiscall *)(GASObjectInterface *))(*(void ***)p->unk8)[18])(p->unk8))
    {
        GASRectangleObject *r = new GASRectangleObject(p->unk18);
        rect = r;
    }
    else
    {
        rect = static_cast<GASRectangleObject *>(p->unk8);
        if (rect)
        {
            rect->GRefCountBase<GASObject>::unk8->addRef(rect);
        }
    }
    p->unk4->FUN_00984200(rect);
    if (p->unk1C > 0)
    {
        Value vals[4];
        vals[0].type = 0;
        vals[1].type = 0;
        vals[2].type = 0;
        vals[3].type = 0;
        vals[0].FUN_00983480(p->FUN_00983430(0));
        if (p->unk1C > 1)
        {
            vals[1].FUN_00983480(p->FUN_00983430(1));
            if (p->unk1C > 2)
            {
                vals[2].FUN_00983480(p->FUN_00983430(2));
                if (p->unk1C > 3)
                {
                    vals[3].FUN_00983480(p->FUN_00983430(3));
                }
            }
        }
        rect->FUN_009A6040(&p->unk18->unk78, vals);
        int i = 3;
        Value *it = &vals[4];
        do
        {
            --it;
            if (it->type >= 5)
            {
                it->FUN_00983360();
            }
            --i;
        } while (i >= 0);
    }
    if (rect)
    {
        rect->GRefCountBase<GASObject>::unk8->release(rect, 0);
    }
}

// From src/ThirdParty_Scaleform/0x009A8DB0_FUN_009A8DB0.cpp
// FUNCTION: 0x009A8DB0
Token Lexer::FUN_009A8DB0()
{
    if (current.type == 10)
    {
        return Token(10);
    }
    const unsigned short *p = Advance();
    if (p == end)
    {
        current = Token(10);
    }
    else if (_iswspace(ReadCharacter(p)))
    {
        do
        {
            if (*p == 10)
            {
                ++unk1C;
                unk20 = 0;
            }
            ++unk20;
            ++p;
            if (p == end || !_iswspace(ReadCharacter(p)))
                break;
            ++current.length;
        } while (true);
        current.type = 2;
    }
    else if (iswalpha(ReadCharacter(p)) || *p == '_' || *p == '.')
    {
        ++unk20;
        ++p;
        while (p != end && (iswalnum(ReadCharacter(p)) || *p == '-' || *p == '_'))
        {
            ++current.length;
            ++unk20;
            ++p;
        }
        current.type = 0;
    }
    else if (*p == '"')
    {
        ++unk20;
        ++p;
        if (p != end)
            do
            {
                if (*p == '"')
                    break;
                ++current.length;
                ++(volatile unsigned &)unk20;
                ++p;
            } while (p != end);
        ++unk20;
        ++current.length;
        current.type = 1;
    }
    else if (isdigit(ReadCharacter(p)))
    {
        ++unk20;
        ++p;
        while (p != end && (isdigit(ReadCharacter(p)) || *p == '.'))
        {
            ++current.length;
            ++unk20;
            ++p;
        }
        current.type = 3;
        if (*p == '.')
        {
            ++current.length;
            unk20 += 2;
            p += 2;
            while (p != end && isdigit(ReadCharacter(p)))
            {
                ++current.length;
                ++unk20;
                ++p;
            }
        }
    }
    else if (*p == '#')
    {
        ++unk20;
        ++p;
        while (p != end && iswxdigit(ReadCharacter(p)))
        {
            ++current.length;
            ++unk20;
            ++p;
        }
        current.type = 4;
    }
    else
    {
        switch (*p)
        {
        case ',':
            ++unk20;
            current.type = 5;
            break;
        case ';':
            ++unk20;
            current.type = 8;
            break;
        case ':':
            ++unk20;
            current.type = 9;
            break;
        case '{':
            ++unk20;
            current.type = 6;
            break;
        case '}':
            ++unk20;
            current.type = 7;
            break;
        default:
            ++unk20;
            current.type = 11;
        }
    }
    return current;
}

// From src/ThirdParty_Scaleform/0x009A9E10_FUN_009A9E10.cpp
// FUNCTION: 0x009A9E10
void __stdcall FUN_009A9E10(List *list, Entries *entries)
{
    unsigned i = 0;
    if (entries->data[0].type == 2)
    {
        i = 1;
        if (entries->size < 2)
            return;
    }
    Entry *e = &entries->data[i];
    if (e->type != 0 && (e->type != 1 || e->length <= 2))
        return;
    unsigned length = e->length;
    const char *text = e->text;
    if (e->type == 1)
    {
        ++text;
        length -= 2;
    }
    unsigned n = length < 6 ? length : 6;
    if (FUN_00985740(text, "normal", n) == 0)
    {
        for (unsigned j = 0; j < list->size; ++j)
            list->data[j]->FUN_009A0E80(0);
    }
    else
    {
        if (length >= 6)
            length = 6;
        if (FUN_00985740(text, "italic", length) == 0)
            for (unsigned j = 0; j < list->size; ++j)
                list->data[j]->FUN_009A0E80(1);
    }
}

// From src/ThirdParty_Scaleform/0x009ABEF0_FUN_009ABEF0.cpp
// FUNCTION: 0x009ABEF0
struct Owner
{
    char FUN_009ABEF0(int a, int b);
};
char Owner::FUN_009ABEF0(int a, int b)
{
    void *self = this;
    StyleParser p;
    GArrayDataBase<GFxTextFormat *> arr;
    arr.Data = 0;
    arr.Size = 0;
    arr.Policy = 0;
    TextStyleParserHandler<char> handler(self);
    char r = p.FUN_009AAFA0(a, b, &handler, &arr);
    return r;
}
