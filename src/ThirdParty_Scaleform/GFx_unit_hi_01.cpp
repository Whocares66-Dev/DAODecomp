namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
struct Value
{
    int a, b, c;
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980BF0();
    void FUN_00980E50(const Value &);
};
struct Data
{
    unsigned char type;
    unsigned char p1, p2, p3;
    int a, b, c;
    void FUN_00983480(const void *);
    void FUN_00983360();
};
struct Key;
struct Table
{
    int a;
    void FUN_0099DAC0(Key **, const Value &, bool);
};
struct Context
{
    int a;
    unsigned char b;
};
class GASStringContext;
class GASString;
class GASFunctionRef;
class GASValue;
struct GASObject
{
    int pad[5];
    Table *table;
    virtual bool Watch(GASStringContext *, const GASString &, const GASFunctionRef &, const GASValue &);
};
// Copies a value and associates it with a key in the object's table.
// From src/ThirdParty_Scaleform/0x0099DC90_FUN_0099DC90.cpp
// FUNCTION: 0x0099DC90
bool GASObject::Watch(GASStringContext *psc, const GASString &name, const GASFunctionRef &callback,
                      const GASValue &user)
{
    Context *context = (Context *)psc;
    Key **key = (Key **)&name;
    const Value *value = (const Value *)&callback;
    const void *data = &user;
    Value local;
    Data d;
    local.FUN_00980BA0(0, 0);
    d.type = 0;
    local.FUN_00980E50(*value);
    d.FUN_00983480(data);
    if (!table)
    {
        Table *p = (Table *)GMemory::Alloc(4);
        if (p)
            p->a = 0;
        else
            p = 0;
        table = p;
    }
    table->FUN_0099DAC0(key, local, context->b > 6);
    if (d.type >= 5)
        d.FUN_00983360();
    local.FUN_00980BF0();
    return true;
}

struct Obj;
struct VTable
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int unk0, unk4;
    VTable *unk8;
};
struct Item;
struct ItemVTable
{
    void *unk0;
    void *unk4;
    int(__thiscall *type)(Item *);
    void *pad[15];
    bool(__thiscall *test)(Item *);
};
struct Item
{
    ItemVTable *vtable;
};
struct Target
{
    char unk0;
    void FUN_00983360();
    void FUN_00984200(Obj *);
};
struct Args
{
    int unk0;
    Target *unk4;
    Item *unk8;
};
// Checks the item and passes its associated object to the target.
// From src/ThirdParty_Scaleform/0x009A46A0_FUN_009A46A0.cpp
// FUNCTION: 0x009A46A0
void FUN_009A46A0(Args *arg)
{
    if (arg->unk8 && arg->unk8->vtable->type(arg->unk8) == 0x23 && !arg->unk8->vtable->test(arg->unk8))
    {
        Obj *p = arg->unk8 ? (Obj *)((char *)arg->unk8 - 0x10) : 0;
        if (p)
            p->unk8->add(p);
        arg->unk4->FUN_00984200(p);
        if (p)
            p->unk8->release(p, 0);
    }
    else
    {
        Target *p = arg->unk4;
        p->FUN_00983360();
        p->unk0 = 1;
    }
}

struct RefThingCtor
{
    int FUN_00983240(int);
};
struct State
{
    int pad0;
    char *output;
    int pad8[4];
    unsigned position;
    int limit;
    char *FUN_00983430(unsigned);
};
struct Output
{
    void FUN_00983360();
};

void FUN_009A4920(int, int);
// Forwards the current state entry to an output buffer, then parses from offset
// 0x78.
// From src/ThirdParty_Scaleform/0x009A4A20_FUN_009A4A20.cpp
// FUNCTION: 0x009A4A20
void FUN_009A4A20(State *self)
{
    if (self->limit >= 1)
    {
        int value = ((RefThingCtor *)self->FUN_00983430(0))->FUN_00983240(self->position);
        Output *out = (Output *)self->output;
        out->FUN_00983360();
        *(char *)out = 0;
        FUN_009A4920(self->position + 0x78, value);
    }
}

class FUN_009A02A0_Class
{
  public:
    void FUN_009A02A0(unsigned char);
};
struct Entry
{
    int type;
    const wchar_t *text;
    unsigned length;
};
struct Entries
{
    Entry *entries;
    unsigned count;
};
struct Objects
{
    FUN_009A02A0_Class **objects;
    unsigned count;
};
int __cdecl FUN_00985880(const wchar_t *, const char *, int);
// Applies a parsed boolean value to each object in the collection.
// From src/ThirdParty_Scaleform/0x009AA5C0_FUN_009AA5C0.cpp
// FUNCTION: 0x009AA5C0
void __stdcall FUN_009AA5C0(Objects *objects, Entries *entries)
{
    unsigned index = 0;
    if (entries->entries[0].type == 2)
    {
        index = 1;
        if (entries->count < 2)
            return;
    }
    Entry *entry = &entries->entries[index];
    if (entry->type == 0 || (entry->type == 1 && entry->length > 2))
    {
        unsigned length = entry->length;
        const wchar_t *text = entry->text;
        if (entry->type == 1)
        {
            text = (const wchar_t *)((const char *)text + 2);
            length -= 2;
        }
        unsigned n = length < 4 ? length : 4;
        if (FUN_00985880(text, "true", n) == 0)
        {
            for (unsigned i = 0; i < objects->count; ++i)
                objects->objects[i]->FUN_009A02A0(1);
        }
        else
        {
            n = length < 5 ? length : 5;
            if (FUN_00985880(text, "false", n) == 0)
                for (unsigned i = 0; i < objects->count; ++i)
                    objects->objects[i]->FUN_009A02A0(0);
        }
    }
}

#include "CSSHandler.h" // verified class header (tools/adopt.py)
enum TokenKind
{
    Identifier = 0,
    Whitespace = 2,
    Comma = 5,
    OpenBrace,
    CloseBrace,
    Semicolon,
    Colon,
    EndOfInput,
    NoToken
};

struct Token
{
    TokenKind type;
    const wchar_t *start;
    unsigned length;
};

struct Lexer
{
    const wchar_t *begin;
    const wchar_t *end;
    Token current;
    unsigned line, column;
    unsigned unk1C, unk20;

    Token FUN_009A8DB0();
};

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size, packedCapacity;

    void FUN_009A9BA0(unsigned);

    __forceinline void Append(const T &item)
    {
        unsigned count = size + 1;
        FUN_009A9BA0(count);
        data[count - 1] = item;
    }
};

class GFxTextFormat;
typedef GArrayDataBase<GFxTextFormat *> Formats;

struct StyleParseState
{
    Token selector, property;
    GArrayDataBase<Token> values;
    bool partialSelector, readingValue;
    unsigned line, column;

    char FUN_009AB2F0(const wchar_t *, unsigned, CSSHandler<wchar_t> *, Formats *);
};

// Parses wide CSS text and reports selectors, declarations, and rule endings to
// the handler.
// From src/ThirdParty_Scaleform/0x009AB2F0_FUN_009AB2F0.cpp
// FUNCTION: 0x009AB2F0
char StyleParseState::FUN_009AB2F0(const wchar_t *text, unsigned length, CSSHandler<wchar_t> *handler, Formats *formats)
{
    Lexer lexer;
    lexer.begin = text;
    lexer.end = text + length;
    lexer.current.type = NoToken;
    lexer.current.start = 0;
    lexer.current.length = 0;
    lexer.line = 1;
    lexer.column = 1;
    lexer.unk1C = 0;
    lexer.unk20 = 0;

    bool haveLookahead = false;
    enum State
    {
        ReadSelector,
        ReadProperty,
        ReadValue,
        Finished,
        Failed
    };
    State state;
    Token token;
nextSelector:
    state = ReadSelector;
    while (state != Failed)
    {
        token = lexer.FUN_009A8DB0();
        if (token.type == EndOfInput)
            state = Finished;

        switch (state)
        {
        case ReadSelector:
            switch (token.type)
            {
            case Identifier:
                if (!partialSelector)
                {
                    selector = token;
                    token = lexer.FUN_009A8DB0();
                    if (token.type == Colon)
                    {
                        selector.length += token.length;
                        partialSelector = true;
                        break;
                    }
                    haveLookahead = true;
                }
                else
                {
                    selector.length += token.length;
                }
                handler->OnSelector(&selector, formats);
                if (!haveLookahead)
                    token = lexer.FUN_009A8DB0();
                else
                    haveLookahead = false;
                if (token.type == Whitespace)
                    token = lexer.FUN_009A8DB0();

                switch (token.type)
                {
                case Comma:
                    partialSelector = false;
                    goto nextSelector;
                case OpenBrace:
                    state = ReadProperty;
                    partialSelector = false;
                    break;
                default:
                    state = Failed;
                    break;
                }
                break;
            case Whitespace:
                if (partialSelector)
                    state = Failed;
                break;
            default:
                state = Failed;
                break;
            }
            break;

        case ReadProperty:
            switch (token.type)
            {
            case Identifier:
                property = token;
                token = lexer.FUN_009A8DB0();
                if (token.type == Whitespace)
                    token = lexer.FUN_009A8DB0();
                state = token.type == Colon ? ReadValue : Failed;
                break;
            case Whitespace:
                break;
            case CloseBrace:
                handler->OnEndRule(formats);
                state = ReadSelector;
                break;
            default:
                state = Failed;
                break;
            }
            break;

        case ReadValue:
            switch (token.type)
            {
            case CloseBrace:
                handler->OnDeclaration(&property, &values, formats);
                handler->OnEndRule(formats);
                readingValue = false;
                state = ReadSelector;
                break;
            case Semicolon:
                handler->OnDeclaration(&property, &values, formats);
                readingValue = false;
                state = ReadProperty;
                break;
            default:
                if (!readingValue)
                {
                    values.FUN_009A9BA0(0);
                    readingValue = true;
                    if (token.type == Whitespace)
                        token = lexer.FUN_009A8DB0();
                    line = lexer.line;
                    column = lexer.column;
                }
                values.Append(token);
                break;
            }
            break;

        default:
            goto done;
        }
    }
done:
    return state == Finished;
}

#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct GValue
{
    int type;
    int pad;
    double number;
};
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
struct GTarget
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
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58(void *);
};
struct GOwner
{
    virtual void f00();
    virtual void f04();
    virtual void f08(void *);
};
struct GData
{
    int a, b;
    GOwner *owner;
};
struct GRef
{
    int a, b;
    LONG refs;
    int data;
};
struct GInput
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
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual GData *f48();
    void FUN_0097B3D0(GRef **);
};
int **__fastcall FUN_0090F280(int **);
namespace _anon_2DF6E4B4
{
class LangBarLoader
{
    char pad[0x34];
    GTarget *target;
    GInterface **iface;

  public:
    void FUN_009AEF10(int, GInput *);
};
} // namespace _anon_2DF6E4B4
// Updates the language bar state and notifies the script interface.
// From src/ThirdParty_Scaleform/0x009AEF10_FUN_009AEF10.cpp
// FUNCTION: 0x009AEF10
void _anon_2DF6E4B4::LangBarLoader::FUN_009AEF10(int unused, GInput *input)
{
    if (input)
    {
        GData *data = input->f48();
        if (data->owner)
            data->owner->f08(data);
        GRef *ref;
        FUN_0090F280((int **)&ref);
        input->FUN_0097B3D0(&ref);
        target->f58(&ref->data);
        GRef *saved = ref;
        if (InterlockedExchangeAdd(&saved->refs, -1) - 1 == 0)
            GMemory::Free(saved);
    }
    else
        target->f58(0);
    if (*iface)
    {
        GValue v;
        v.type = 3;
        v.number = 2.0;
        (*iface)->f2c("_global.gfx_ime_lang_bar_state", &v, 1);
    }
}

class GASNumberObject
{
  public:
    GASNumberObject(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASNumberCtorFunction
{
  public:
    GASNumberObject *vfunction13(int arg);
};
// Allocates and initializes a GASNumberObject for the constructor function.
// From src/ThirdParty_Scaleform/0x009B3810_FUN_009B3810.cpp
// FUNCTION: 0x009B3810
GASNumberObject *GASNumberCtorFunction::vfunction13(int arg)
{
    GASNumberObject *p = (GASNumberObject *)GMemory::Alloc(0x40);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASNumberObject(arg);
    }
    return 0;
}

// Initializes eight words by repeatedly applying a xorshift transform.
static struct
{
    unsigned state[8];
    // From src/ThirdParty_Scaleform/0x009B39E0_FUN_009B39E0.cpp
    // FUNCTION: 0x009B39E0
    __declspec(noinline) void FUN_009B39E0(unsigned input)
    {
        unsigned seed = input;
        for (int i = 0; i < 8; ++i)
        {
            seed ^= seed << 13;
            seed ^= seed >> 17;
            seed ^= seed << 5;
            state[i] = seed;
        }
    }
} instance;

void use(unsigned s)
{
    instance.FUN_009B39E0(s);
}

class ScaleformObject
{
  public:
    unsigned char pad0[0x679];
    unsigned char unk679, unk67A, unk67B;
    unsigned char FUN_009B3C90(unsigned offset);
};
// Returns the byte associated with one of three queried field offsets.
// From src/ThirdParty_Scaleform/0x009B3C90_FUN_009B3C90.cpp
// FUNCTION: 0x009B3C90
unsigned char ScaleformObject::FUN_009B3C90(unsigned offset)
{
    switch (offset)
    {
    case 0x14:
        return unk67A;
    case 0x90:
        return unk679;
    case 0x91:
        return unk67B;
    default:
        return 0;
    }
}

class GASEnvironment;
class RefObj
{
  public:
    char *text;
    int unk4, unk8;
    int refs;
    void FUN_009802B0() throw();
};
class GASString
{
  public:
    RefObj *p;
    ~GASString() throw()
    {
        RefObj *q = p;
        --q->refs;
        if (q->refs == 0)
            q->FUN_009802B0();
    }
    operator const char *() const
    {
        return p->text;
    }
};
class GASValue
{
  public:
    unsigned char type;
    int pad[3];
    GASValue() : type(0)
    {
    }
    ~GASValue() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
    GASString FUN_00983980(GASEnvironment *, int) const throw();
    void FUN_00983360() throw();
};
class RCPtr
{
  public:
    int *p;
    void FUN_0090F6E0(const char *) throw();
    void FUN_0090F970(const char *) throw();
};
struct FUN_009B5F30_Class
{
    int pad[13];
    GASValue **values;
    unsigned count;
    int unk3c;
    RCPtr str;
    const char *FUN_009B5F30(GASEnvironment *, const char *);
};
// Converts the array values to strings and joins them with a separator.
// From src/ThirdParty_Scaleform/0x009B5F30_FUN_009B5F30.cpp
// FUNCTION: 0x009B5F30
const char *FUN_009B5F30_Class::FUN_009B5F30(GASEnvironment *env, const char *separator)
{
    str.FUN_0090F6E0("");
    GASValue empty;
    for (unsigned i = 0; i < count; ++i)
    {
        if (i)
            str.FUN_0090F970(separator);
        if (values[i])
        {
            GASString text = values[i]->FUN_00983980(env, -1);
            str.FUN_0090F970(text);
        }
        else
        {
            GASString text = empty.FUN_00983980(env, -1);
            str.FUN_0090F970(text);
        }
    }
    return (const char *)str.p + 12;
}

class Outer
{
  public:
    void FUN_009C0300(int, int, int, int, int, int);
};
class GASMouseCtorFunction
{
  public:
    void vfunction2(int, int);
};
// From src/ThirdParty_Scaleform/0x009C06A0_FUN_009C06A0.cpp
// FUNCTION: 0x009C06A0
void GASMouseCtorFunction::vfunction2(int a, int b)
{
    ((Outer *)((char *)this - 0x34))->FUN_009C0300(a, b, 0x5f, 0, 0, 0);
}

struct Point
{
    float x, y;
};

struct PathData
{
    char pad[0x14];
    Point **pages;
};

struct Path
{
    PathData *data;
    unsigned count, start;
    int left, right, unk14;

    __forceinline Point &at(unsigned j)
    {
        j += start;
        return data->pages[j >> 8][j & 255];
    }
};

struct Shape
{
    char pad[0x1c];
    unsigned count;
    char pad20[8];
    Path **pages;

    bool FUN_009D5DC0(float x, float y, bool winding);
};

// Tests whether the point is inside the filled paths using winding or parity.
// From src/ThirdParty_Scaleform/0x009D5DC0_FUN_009D5DC0.cpp
// FUNCTION: 0x009D5DC0
bool Shape::FUN_009D5DC0(float x, float y, bool winding)
{
    int result = 0;
    unsigned i = 0;
    unsigned n = count;
    if (n > 0)
    {
        do
        {
            Path &p = pages[i >> 6][i & 63];
            int left = p.left, right = p.right;
            if (left != right && p.count > 1)
            {
                for (unsigned step = 1; step < p.count; ++step)
                {
                    Point a = p.at(step - 1);
                    Point b = p.at(step);
                    if (a.y != b.y)
                    {
                        int dir = 1;
                        if (b.y < a.y)
                        {
                            a = p.at(step);
                            b = p.at(step - 1);
                            dir = -1;
                        }
                        if (y >= a.y && y < b.y)
                        {
                            double cross = x;
                            cross -= b.x;
                            cross *= b.y - a.y;
                            cross -= (b.x - a.x) * (y - b.y);
                            if ((float)cross > 0.0f)
                            {
                                if (winding)
                                {
                                    if (left >= 0)
                                        result += (left + 1) * dir;
                                    if (right >= 0)
                                        result -= (right + 1) * dir;
                                }
                                else
                                {
                                    if (left >= 0)
                                        result ^= 1;
                                    if (right >= 0)
                                        result ^= 1;
                                }
                            }
                        }
                    }
                }
            }
        } while (++i < n);
    }
    return result != 0;
}

class ChunkedByteBuffer
{
  public:
    unsigned int size, count, unk08;
    unsigned char **chunks;
    void FUN_009D79A0(unsigned int);
    void Push(const unsigned char *);
    __forceinline void write(unsigned char v)
    {
        unsigned int i = size >> 12;
        if (i >= count)
            FUN_009D79A0(i);
        chunks[i][size & 4095] = v;
        ++size;
    }
};
// Packs four signed integers into a variable-length byte sequence.
// From src/ThirdParty_Scaleform/0x009D91E0_FUN_009D91E0.cpp
// FUNCTION: 0x009D91E0
int __fastcall FUN_009D91E0(ChunkedByteBuffer **self, void *, int a, int b, int c, int d)
{
    int lo = a, hi = a;
    if (b < lo)
        lo = b;
    if (b > hi)
        hi = b;
    if (c < lo)
        lo = c;
    if (c > hi)
        hi = c;
    if (d < lo)
        lo = d;
    if (d > hi)
        hi = d;
    if (lo >= -16 && hi <= 15)
    {
        {
            unsigned char v = (unsigned char)(8 | (unsigned char)(a << 4));
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)((((unsigned char)(a >> 4) & 1) | (unsigned char)(b << 1)) & 63) |
                              (unsigned char)(c << 6);
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 2) & 7) | (unsigned char)(d << 3));
            self[0]->write(v);
        }
        return 3;
    }
    if (lo >= -64 && hi <= 63)
    {
        {
            unsigned char v = (unsigned char)(9 | (unsigned char)(a << 4));
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 4) & 7) | (unsigned char)(b << 3));
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 5) & 3) | (unsigned char)(c << 2));
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 6) & 1) | (unsigned char)(d << 1));
            self[0]->write(v);
        }
        return 4;
    }
    if (lo >= -256 && hi <= 255)
    {
        {
            unsigned char v = (unsigned char)(10 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 4) & 31) | (unsigned char)(b << 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 3) & 63) | (unsigned char)(c << 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 2) & 127) | (unsigned char)(d << 7));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 1));
            self[0]->Push(&v);
        }
        return 5;
    }
    if (lo >= -1024 && hi <= 1023)
    {
        {
            unsigned char v = (unsigned char)(11 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 4) & 127) | (unsigned char)(b << 7));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 9) & 3) | (unsigned char)(c << 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 6) & 31) | (unsigned char)(d << 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 3));
            self[0]->Push(&v);
        }
        return 6;
    }
    if (lo >= -4096 && hi <= 4095)
    {
        {
            unsigned char v = (unsigned char)(12 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(a >> 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 12) & 1) | (unsigned char)(b << 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 7) & 63) | (unsigned char)(c << 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(c >> 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 10) & 7) | (unsigned char)(d << 3));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 5));
            self[0]->Push(&v);
        }
        return 7;
    }
    if (lo >= -16384 && hi <= 16383)
    {
        {
            unsigned char v = (unsigned char)(13 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(a >> 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 12) & 7) | (unsigned char)(b << 3));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 13) & 3) | (unsigned char)(c << 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(c >> 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 14) & 1) | (unsigned char)(d << 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 7));
            self[0]->Push(&v);
        }
        return 8;
    }
    if (lo >= -65536 && hi <= 65535)
    {
        {
            unsigned char v = (unsigned char)(14 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(a >> 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 12) & 31) | (unsigned char)(b << 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 3));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 11) & 63) | (unsigned char)(c << 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(c >> 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 10) & 127) | (unsigned char)(d << 7));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 9));
            self[0]->Push(&v);
        }
        return 9;
    }
    {
        {
            unsigned char v = (unsigned char)(15 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(a >> 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 12) & 127) | (unsigned char)(b << 7));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 9));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 17) & 3) | (unsigned char)(c << 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(c >> 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 14) & 31) | (unsigned char)(d << 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 3));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 11));
            self[0]->Push(&v);
        }
        return 10;
    }
}

struct Header
{
    int unk0;
    unsigned int limit;
};

struct Cursor
{
    Header *unk0;
    int unk4;
    unsigned int index;
    int pad0c[3];
    int unk18;
    int unk1c;

    int FUN_009DC020() const;
};

// Returns false when the index is below the limit and the flag is set.\n//
// From src/ThirdParty_Scaleform/0x009DC020_FUN_009DC020.cpp
// FUNCTION: 0x009DC020
int Cursor::FUN_009DC020() const
{
    if (index < unk0->limit && unk1c != 0)
    {
        return 0;
    }
    return 1;
}

struct Vertex
{
    unsigned a, b, c;
};
struct Point2
{
    float x, y;
};
struct Point3
{
    float x, y, z;
};
struct Input
{
    int valid;
    int unk4;
    void *data;
    int *type;
};
void __cdecl FUN_009EB390(Point2 *, Point2 *, Point2 *, unsigned, unsigned, unsigned);
void __cdecl FUN_009EB820(Point3 *, Point3 *, Point3 *, unsigned, unsigned, unsigned);
struct FUN_009EBDC0_Class
{
    char pad0[12];
    Vertex **vertices;
    char pad10[0x60];
    unsigned count;
    char pad74[8];
    Vertex **triangles;
    void FUN_009EBDC0(Input *input);
};
// Processes indexed triangles using the input's coordinate format.
// From src/ThirdParty_Scaleform/0x009EBDC0_FUN_009EBDC0.cpp
// FUNCTION: 0x009EBDC0
void FUN_009EBDC0_Class::FUN_009EBDC0(Input *input)
{
    if (input->valid)
    {
        switch (*input->type)
        {
        case 3: {
            Point2 *points = (Point2 *)input->data;
            for (unsigned i = 0; i < count; ++i)
            {
                Vertex *t = &triangles[i >> 6][i & 63];
                unsigned c = t->c, b = t->b, a = t->a;
                FUN_009EB390(&points[a], &points[b], &points[c], vertices[a >> 6][a & 63].c, vertices[b >> 6][b & 63].c,
                             vertices[c >> 6][c & 63].c);
            }
            break;
        }
        case 4: {
            Point3 *points = (Point3 *)input->data;
            for (unsigned i = 0; i < count; ++i)
            {
                Vertex *t = &triangles[i >> 6][i & 63];
                unsigned c = t->c, b = t->b, a = t->a;
                FUN_009EB820(&points[a], &points[b], &points[c], vertices[a >> 6][a & 63].c, vertices[b >> 6][b & 63].c,
                             vertices[c >> 6][c & 63].c);
            }
            break;
        }
        }
    }
}
