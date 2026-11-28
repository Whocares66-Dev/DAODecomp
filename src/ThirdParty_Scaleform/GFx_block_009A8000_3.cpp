#include <ctype.h>

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct Log;
struct RefThing;
struct RefVtable
{
    void(__thiscall *addref)(RefThing *);
    void(__fastcall *release)(RefThing *, int);
};
struct RefThing
{
    int unk0, unk4;
    RefVtable *unk8;
    int *FUN_00419080();
};
struct Value
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int unk4, unk8, index;
    RefThing *FUN_00983120(Log *);
    void FUN_00983360();
};
struct ArrayEntry
{
    int *ref;
    RefThing *object;
    __forceinline void Assign(RefThing *obj)
    {
        object = obj;
        if (obj)
        {
            int *newRef = obj->FUN_00419080();
            int *old = ref;
            if (old && --*old == 0)
                GMemory::Free(old);
            ref = newRef;
        }
        else
        {
            int *old = ref;
            if (old && --*old == 0)
                GMemory::Free(old);
            ref = 0;
        }
    }
};
struct ArrayData
{
    ArrayEntry *entries;
    int unk4, unk8;
    void FUN_00924580(unsigned);
};
struct Interface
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
    virtual void f2c();
    virtual void f30();
    virtual bool f34(void *, void *, Value *);
};
struct Argument
{
    char *unk0;
};
struct GASObject
{
    char pad[0x38];
    ArrayData *unk38;
    void FUN_009A8280(Argument *, unsigned, Interface *);
};
// Initializes the array or resolves and stores a referenced object.

class GASRectangleObject
{
  public:
    GASRectangleObject(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASRectangleCtorFunction
{
  public:
    GASRectangleObject *vfunction13(int arg);
};

struct Token
{
    int type;
    char *start;
    int length;
    Token() : start(0), length(0), type(10)
    {
    }
};
struct State
{
    char *cur, *end;
    Token token;
    int line, col, dl, dc;
};
// Scans the next token from the input.

struct FUN_009A0280_Class
{
    void FUN_009A0280(unsigned char);
};
struct List
{
    FUN_009A0280_Class **data;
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
// Applies none or underline styling to each object according to the supplied
// entry.

// From src/ThirdParty_Scaleform/0x009A8280_FUN_009A8280.cpp
// FUNCTION: 0x009A8280
void GASObject::FUN_009A8280(Argument *arg, unsigned count, Interface *iface)
{
    if (!(unk38 || iface))
    {
        ArrayData *p = (ArrayData *)GMemory::Alloc(12);
        if (p)
        {
            p->entries = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->FUN_00924580(count);
        }
        else
            p = 0;
        unk38 = p;
        return;
    }
    Value v;
    v.type = 0;
    Argument *a = arg;
    char *name = a->unk0 + 0x11c;
    if (((Interface *)((char *)iface + 0x10))->f34(a, name, &v))
    {
        RefThing *obj = v.FUN_00983120(0);
        if (obj)
            obj->unk8->addref(obj);
        ArrayEntry *entry = &unk38->entries[count];
        entry->Assign(obj);
        if (obj)
            obj->unk8->release(obj, 0);
    }
    if (v.type >= 5)
        v.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x009A8440_FUN_009A8440.cpp
// FUNCTION: 0x009A8440
GASRectangleObject *GASRectangleCtorFunction::vfunction13(int arg)
{
    GASRectangleObject *p = (GASRectangleObject *)GMemory::Alloc(0x30);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASRectangleObject(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009A8AC0_FUN_009A8AC0.cpp
// FUNCTION: 0x009A8AC0
Token *__fastcall FUN_009A8AC0(State *s, void *, Token *__restrict out)
{
    if (s->token.type == 10)
    {
        out->Token::Token();
        return out;
    }
    s->cur += s->token.length;
    s->line += s->dl;
    s->col += s->dc;
    s->token.start = s->cur;
    s->token.length = 1;
    s->dl = 0;
    s->dc = 0;
    char *p = s->token.start;
    if (p == s->end)
    {
        s->token = Token();
    }
    else if (isspace(*p))
    {
        do
        {
            if (*p == '\n')
            {
                ++s->dl;
                s->dc = 0;
            }
            ++s->dc;
            ++p;
            if (p == s->end || !isspace(*p))
                break;
            ++s->token.length;
        } while (1);
        s->token.type = 2;
    }
    else if (isalpha(*p) || *p == '_' || *p == '.')
    {
        ++s->dc;
        ++p;
        while (p != s->end && (isalnum(*p) || *p == '-' || *p == '_'))
        {
            ++s->token.length;
            ++s->dc;
            ++p;
        }
        s->token.type = 0;
    }
    else if (*p == '"')
    {
        ++s->dc;
        ++p;
        while (p != s->end && *p != '"')
        {
            ++s->token.length;
            ++(volatile int &)s->dc;
            ++p;
        }
        ++s->dc;
        ++s->token.length;
        s->token.type = 1;
    }
    else if (isdigit(*p))
    {
        ++s->dc;
        ++p;
        while (p != s->end && (isdigit(*p) || *p == '.'))
        {
            ++s->token.length;
            ++s->dc;
            ++p;
        }
        s->token.type = 3;
        if (*p == '.')
        {
            ++s->token.length;
            s->dc += 2;
            p += 2;
            while (p != s->end && isdigit(*p))
            {
                ++s->token.length;
                ++s->dc;
                ++p;
            }
        }
    }
    else if (*p == '#')
    {
        ++s->dc;
        ++p;
        while (p != s->end && isxdigit(*p))
        {
            ++s->token.length;
            ++s->dc;
            ++p;
        }
        s->token.type = 4;
    }
    else
    {
        switch (*p)
        {
        case ',':
            ++s->dc;
            s->token.type = 5;
            break;
        case ';':
            ++s->dc;
            s->token.type = 8;
            break;
        case ':':
            ++s->dc;
            s->token.type = 9;
            break;
        case '{':
            ++s->dc;
            s->token.type = 6;
            break;
        case '}':
            ++s->dc;
            s->token.type = 7;
            break;
        default:
            ++s->dc;
            s->token.type = 11;
        }
    }
    *out = s->token;
    return out;
}

// From src/ThirdParty_Scaleform/0x009AA230_FUN_009AA230.cpp
// FUNCTION: 0x009AA230
void __stdcall FUN_009AA230(List *list, Entries *entries)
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
    unsigned n = length < 4 ? length : 4;
    if (FUN_00985740(text, "none", n) == 0)
    {
        for (unsigned j = 0; j < list->size; ++j)
            list->data[j]->FUN_009A0280(0);
    }
    else
    {
        if (length >= 9)
            length = 9;
        if (FUN_00985740(text, "underline", length) == 0)
            for (unsigned j = 0; j < list->size; ++j)
                list->data[j]->FUN_009A0280(1);
    }
}
