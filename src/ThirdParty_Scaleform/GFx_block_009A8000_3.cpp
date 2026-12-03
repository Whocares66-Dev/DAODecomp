#include <ctype.h>

struct GFxCssLexToken
{
    int type;
    char *start;
    int length;
    GFxCssLexToken() : start(0), length(0), type(10)
    {
    }
};

struct GFxCssLexState
{
    char *cur, *end;
    GFxCssLexToken token;
    int line, col, dl, dc;
};

// Scans the next CSS token from the input.
// From src/ThirdParty_Scaleform/0x009A8AC0_FUN_009A8AC0.cpp
// FUNCTION: 0x009A8AC0
GFxCssLexToken *__fastcall FUN_009A8AC0(GFxCssLexState *s, void *, GFxCssLexToken *__restrict out)
{
    if (s->token.type == 10)
    {
        out->GFxCssLexToken::GFxCssLexToken();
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
        s->token = GFxCssLexToken();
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
