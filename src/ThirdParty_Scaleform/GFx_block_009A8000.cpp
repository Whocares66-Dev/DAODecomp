#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include "gfx/GRefCount.h"
#include "gfx/Text/GFxStyleSheet.h"
#include "CSSHandler.h" // verified class header (tools/adopt.py)

__forceinline unsigned int ReadCharacter(const unsigned short *p)
{
    return *p;
}
extern "C" int __cdecl _iswspace(unsigned int);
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

// Parses a text/CSS style string with a TextStyleParserHandler and returns the
// parser's result.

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
    bool FUN_009AAFA0(int a, int b, CSSHandler<char> *h, GArrayDataBase<GFxTextFormat *> *arr) throw();
};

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

// From src/ThirdParty_Scaleform/0x009ABEF0_FUN_009ABEF0.cpp
// FUNCTION: 0x009ABEF0
template <> bool GFxTextStyleManager::ParseCSSImpl<char>(const char *buffer, UPInt len)
{
    StyleParser p;
    GArrayDataBase<GFxTextFormat *> arr;
    arr.Data = 0;
    arr.Size = 0;
    arr.Capacity = 0;
    TextStyleParserHandler<char> handler(this);
    bool r = p.FUN_009AAFA0((int)buffer, (int)len, &handler, &arr);
    return r;
}
