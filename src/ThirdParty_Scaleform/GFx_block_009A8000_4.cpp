#include "gfx/GMemory.h"
#include <windows.h>
#include <stdlib.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

struct StringData
{
    unsigned sizeAndFlags;
    unsigned unk4;
    LONG refs;
    char text[1];

    __forceinline void Release()
    {
        if (InterlockedExchangeAdd(&refs, -1) - 1 == 0)
            GMemory::Free(this);
    }
};

struct String
{
    StringData *data;
    void FUN_0090F450(unsigned character);
    void FUN_0090F610(const char *text, unsigned length);
};

String *__fastcall FUN_0090F280(String *str);

class ScaleformObject
{
  public:
    void FUN_009A0C20(const char *text, unsigned length);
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
    unsigned count;

    __forceinline const Entry &operator[](unsigned index) const
    {
        return data[index];
    }
};

struct Objects
{
    ScaleformObject **data;
    unsigned count;
};

// Builds a comma-separated font family list and applies it to each text format.

struct Fields;
void __fastcall FUN_00985A80(Fields *, float);
struct Value
{
    unsigned type;
    const wchar_t *text;
    int unk8;
};
struct Values
{
    Value *data;
    unsigned size;
};
struct FieldList
{
    Fields **data;
    unsigned size;
};
// Parses a numeric string and applies its nonzero value to each field.

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
int **__fastcall FUN_0090F280(int **);
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    int unk10;
    short unk14, unk16, unk18, unk1A, unk1C;
    int unk20, unk24;
    char unk28;
    short unk2A;
    __forceinline GFxTextParagraphFormat()
        : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk20(0), unk24(0), unk28(0), unk2A(0)
    {
    }
    virtual ~GFxTextParagraphFormat() throw();
};
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    int *unk10;
    int *unk14;
    int unk18, unk1C, unk20;
    short unk24, unk26;
    char unk28;
    short unk2A;
    GFxTextFormat() throw();
    virtual ~GFxTextFormat() throw();
};
// Constructs text and paragraph formatting objects in sequence.

struct Token
{
    int type, start, length;
};
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size, capacity;
    void FUN_009A9BA0(unsigned);
    __forceinline void Append(const T &item)
    {
        unsigned n = size + 1;
        FUN_009A9BA0(n);
        data[n - 1] = item;
    }
};
struct Lexer
{
    int start, end, type, a, b, line, col, c, d;
    Token FUN_009A8AC0();
};
struct Handler
{
    virtual void f0();
    virtual void f1(void *, int);
    virtual void f2(int);
    virtual void f3(Token *, GArrayDataBase<Token> *, int);
};
struct Parser
{
    Token first, second;
    GArrayDataBase<Token> tokens;
    char flag24, flag25;
    int line, col;
    char FUN_009AAFA0(int, int, Handler *, int);
};
// Parses tokens and reports them to a handler.

// From src/ThirdParty_Scaleform/0x009A9220_FUN_009A9220.cpp
// FUNCTION: 0x009A9220
void __stdcall FUN_009A9220(Objects *objects, Entries *entries)
{
    unsigned count = entries->count;
    String families;
    unsigned i = 0;
    FUN_0090F280(&families);

    while (i < count)
    {
        if ((families.data->sizeAndFlags & 0x7fffffff) > 0)
            families.FUN_0090F450(',');

        if ((*entries)[i].type == 2)
        {
            ++i;
            if (count < i + 1)
            {
                families.data->Release();
                return;
            }
        }

        int type = (*entries)[i].type;
        if (type != 0 && (type != 1 || (*entries)[i].length <= 2))
        {
            families.data->Release();
            return;
        }
        const char *text = (*entries)[i].text;
        unsigned length = (*entries)[i].length;
        if (type == 1)
        {
            ++text;
            length -= 2;
        }
        families.FUN_0090F610(text, length);

        while (i < count && (*entries)[i++].type != 5)
        {
            // Skip the remaining tokens up to the next separator.
        }
    }

    for (unsigned j = 0; j < objects->count; ++j)
    {
        ScaleformObject **data = objects->data;
        const char *text = families.data->text;
        _WriteBarrier();
        data[j]->FUN_009A0C20(text, -1);
    }
    families.data->Release();
}

// From src/ThirdParty_Scaleform/0x009A97F0_FUN_009A97F0.cpp
// FUNCTION: 0x009A97F0
void __stdcall FUN_009A97F0(FieldList *fields, Values *values)
{
    unsigned i = 0;
    unsigned index = 0;
    if (values->data[0].type == 2)
    {
        index = 1;
        if (values->size < 2)
            return;
    }
    if (values->data[index].type == 3)
    {
        wchar_t *end = 0;
        const wchar_t *text = values->data[index].text;
        float value = (float)wcstod(text, &end);
        if (value != 0.0f)
        {
            for (i = 0; i < fields->size; ++i)
                FUN_00985A80(fields->data[i], value);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009AAF10_FUN_009AAF10.cpp
// FUNCTION: 0x009AAF10
GFxTextFormat::GFxTextFormat() throw()
{
    FUN_0090F280(&unk10);
    FUN_0090F280(&unk14);
    unk18 = 0;
    unk1C = 0;
    _ReadWriteBarrier();
    unk20 = 0xff000000;
    unk24 = 0;
    unk26 = 0;
    unk28 = 0;
    unk2A = 0;
    SetRefCountMode(1);
    ((GFxTextParagraphFormat *)(this + 1))->GFxTextParagraphFormat::GFxTextParagraphFormat();
}

// From src/ThirdParty_Scaleform/0x009AAFA0_FUN_009AAFA0.cpp
// FUNCTION: 0x009AAFA0
char Parser::FUN_009AAFA0(int start, int size, Handler *handler, int arg)
{
    Lexer lex;
    lex.start = start;
    lex.end = start + size;
    lex.type = 11;
    lex.a = 0;
    lex.b = 0;
    lex.line = 1;
    lex.col = 1;
    lex.c = 0;
    lex.d = 0;
    bool pending = false;
    int state;
    Token t;
reset:
    state = 0;
    while (state != 4)
    {
        t = lex.FUN_009A8AC0();
        if (t.type == 10)
            state = 3;
        switch (state)
        {
        case 0:
            switch (t.type)
            {
            case 0:
                if (!flag24)
                {
                    first = t;
                    t = lex.FUN_009A8AC0();
                    if (t.type == 9)
                    {
                        first.length += t.length;
                        flag24 = 1;
                        break;
                    }
                    pending = true;
                }
                else
                    first.length += t.length;
                handler->f1(this, arg);
                if (!pending)
                    t = lex.FUN_009A8AC0();
                else
                    pending = false;
                if (t.type == 2)
                    t = lex.FUN_009A8AC0();
                switch (t.type)
                {
                case 5:
                    flag24 = 0;
                    goto reset;
                case 6:
                    state = 1;
                    flag24 = 0;
                    break;
                default:
                    state = 4;
                    break;
                }
                break;
            case 2:
                if (flag24)
                    state = 4;
                break;
            default:
                state = 4;
                break;
            }
            break;
        case 1:
            switch (t.type)
            {
            case 0:
                second = t;
                t = lex.FUN_009A8AC0();
                if (t.type == 2)
                    t = lex.FUN_009A8AC0();
                state = t.type == 9 ? 2 : 4;
                break;
            case 2:
                break;
            case 7:
                handler->f2(arg);
                state = 0;
                break;
            default:
                state = 4;
                break;
            }
            break;
        case 2:
            switch (t.type)
            {
            case 7:
                handler->f3(&second, &tokens, arg);
                handler->f2(arg);
                flag25 = 0;
                state = 0;
                break;
            case 8:
                handler->f3(&second, &tokens, arg);
                flag25 = 0;
                state = 1;
                break;
            default:
                if (!flag25)
                {
                    tokens.FUN_009A9BA0(0);
                    flag25 = 1;
                    if (t.type == 2)
                        t = lex.FUN_009A8AC0();
                    line = lex.line;
                    col = lex.col;
                }
                tokens.Append(t);
                break;
            }
            break;
        default:
            goto done;
        }
    }
done:
    return state == 3;
}
