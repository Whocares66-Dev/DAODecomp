// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxCSSValue.h"
#include <ctype.h>

static __forceinline GFxCSSValue<char> MakeEndToken()
{
    GFxCSSValue<char> tok;
    tok.Type = 10;
    tok.pData = 0;
    tok.Length = 0;
    return tok;
}

// Scans the next CSS token from the input.
// From src/ThirdParty_Scaleform/0x009A8AC0_FUN_009A8AC0.cpp
// FUNCTION: 0x009A8AC0
template <> GFxCSSValue<char> GFxCSSLexer<char>::FUN_009A8AC0()
{
    if (current.Type == 10)
    {
        return MakeEndToken();
    }
    begin += current.Length;
    line += prevLine;
    column += prevColumn;
    current.pData = begin;
    current.Length = 1;
    prevLine = 0;
    prevColumn = 0;
    const char *p = current.pData;
    if (p == end)
    {
        current = MakeEndToken();
    }
    else if (isspace(*p))
    {
        do
        {
            if (*p == '\n')
            {
                ++prevLine;
                prevColumn = 0;
            }
            ++prevColumn;
            ++p;
            if (p == end || !isspace(*p))
                break;
            ++current.Length;
        } while (1);
        current.Type = 2;
    }
    else if (isalpha(*p) || *p == '_' || *p == '.')
    {
        ++prevColumn;
        ++p;
        while (p != end && (isalnum(*p) || *p == '-' || *p == '_'))
        {
            ++current.Length;
            ++prevColumn;
            ++p;
        }
        current.Type = 0;
    }
    else if (*p == '"')
    {
        ++prevColumn;
        ++p;
        while (p != end && *p != '"')
        {
            ++current.Length;
            ++(volatile unsigned &)prevColumn;
            ++p;
        }
        ++prevColumn;
        ++current.Length;
        current.Type = 1;
    }
    else if (isdigit(*p))
    {
        ++prevColumn;
        ++p;
        while (p != end && (isdigit(*p) || *p == '.'))
        {
            ++current.Length;
            ++prevColumn;
            ++p;
        }
        current.Type = 3;
        if (*p == '.')
        {
            ++current.Length;
            prevColumn += 2;
            p += 2;
            while (p != end && isdigit(*p))
            {
                ++current.Length;
                ++prevColumn;
                ++p;
            }
        }
    }
    else if (*p == '#')
    {
        ++prevColumn;
        ++p;
        while (p != end && isxdigit(*p))
        {
            ++current.Length;
            ++prevColumn;
            ++p;
        }
        current.Type = 4;
    }
    else
    {
        switch (*p)
        {
        case ',':
            ++prevColumn;
            current.Type = 5;
            break;
        case ';':
            ++prevColumn;
            current.Type = 8;
            break;
        case ':':
            ++prevColumn;
            current.Type = 9;
            break;
        case '{':
            ++prevColumn;
            current.Type = 6;
            break;
        case '}':
            ++prevColumn;
            current.Type = 7;
            break;
        default:
            ++prevColumn;
            current.Type = 11;
        }
    }
    return current;
}
