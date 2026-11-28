#include "NXU/TiXmlBase.h"
#include "TiXmlBase.h"

#include <string.h>
#include "TiXmlString.h"     // verified class header (tools/adopt.py)
#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)

int FUN_004B5940(char *buf, unsigned size, const char *fmt, ...);

static __forceinline void AppendChar(TiXmlString *str, char c)
{
    str->append(&c, 1);
}

int FUN_004B7120(int c, int encoding);
int FUN_004B7140(int c, int encoding);

extern char DAT_00adff52[];

// From src/ThirdParty_TinyXML/0x004B5AA0_TiXmlBase_EncodeString.cpp
// FUNCTION: 0x004B5AA0
void TiXmlBase::EncodeString(const TiXmlString &str, TiXmlString *outString)
{
    int i = 0;
    while (i < (int)str.size())
    {
        unsigned char c = (unsigned char)str.start()[i];
        if (c == '&' && i < ((int)str.size() - 2) && str.start()[i + 1] == '#' && str.start()[i + 2] == 'x')
        {
            while (i < (int)str.size() - 1)
            {
                outString->append(str.start() + i, 1);
                ++i;
                if (str.start()[i] == ';')
                    break;
            }
        }
        else if (c == '&')
        {
            outString->append(entity[0].str, entity[0].strLength);
            ++i;
        }
        else if (c == '<')
        {
            outString->append(entity[1].str, entity[1].strLength);
            ++i;
        }
        else if (c == '>')
        {
            outString->append(entity[2].str, entity[2].strLength);
            ++i;
        }
        else if (c == '\"')
        {
            outString->append(entity[3].str, entity[3].strLength);
            ++i;
        }
        else if (c == '\'')
        {
            outString->append(entity[4].str, entity[4].strLength);
            ++i;
        }
        else if (c < 32)
        {
            char buf[32];
            FUN_004B5940(buf, sizeof(buf), "&#x%02X;", (unsigned)(c & 0xff));
            outString->append(buf, strlen(buf));
            ++i;
        }
        else
        {
            AppendChar(outString, (char)c);
            ++i;
        }
    }
}

// From src/ThirdParty_TinyXML/0x004B7380_TiXmlBase_ReadName.cpp
// FUNCTION: 0x004B7380
const char *TiXmlBase::ReadName(const char *p, TiXmlString *name, int encoding)
{
    name->assign(DAT_00adff52, 0);
    if (p)
    {
        int c0 = (unsigned char)*p;
        if ((char)c0 != 0 && (FUN_004B7120(c0, encoding) || *p == '_'))
        {
            const char *start = p;
            do
            {
                int c = (unsigned char)*p;
                if ((char)c == 0)
                {
                    break;
                }
                if (FUN_004B7140(c, encoding) == 0 && *p != '_' && *p != '-' && *p != '.' && *p != ':')
                {
                    break;
                }
                ++p;
            } while (p != 0);
            if ((int)(p - start) > 0)
            {
                name->assign(start, (unsigned)(p - start));
            }
            return p;
        }
    }
    return 0;
}

// Destructor for TiXmlBase; restores vftable.
// From src/ThirdParty_TinyXML/0x004B5380_FUN_004B5380.cpp
// FUNCTION: 0x004B5380
TiXmlBase::~TiXmlBase()
{
}

#include <ctype.h>

// From src/ThirdParty_TinyXML/0x004B70F0_TiXmlBase_IsWhiteSpace.cpp
// FUNCTION: 0x004B70F0
int TiXmlBase::IsWhiteSpace(unsigned char c)
{
    if (isspace((unsigned int)c) != 0 || c == 10 || c == 13)
        return 1;
    return 0;
}

extern int DAT_00AEED98[];
const char *FUN_004B76B0(const char *p, char *_value, int *length, int encoding);

// From src/ThirdParty_TinyXML/0x004B7C90_TiXmlBase_GetChar.cpp
// FUNCTION: 0x004B7C90
const char *TiXmlBase::GetChar(const char *p, char *_value, int *length, int encoding)
{
    if (encoding == 1)
        *length = DAT_00AEED98[(unsigned char)*p];
    else
        *length = 1;

    if (*length == 1)
    {
        if (*p == '&')
            return FUN_004B76B0(p, _value, length, encoding);
        *_value = *p;
        return p + 1;
    }
    else if (*length)
    {
        for (int i = 0; p[i] && i < *length; ++i)
            _value[i] = p[i];
        return p + (*length);
    }
    return 0;
}

// From src/ThirdParty_TinyXML/0x008DE4E0_TiXmlBase_SkipWhiteSpace.cpp
// FUNCTION: 0x008DE4E0
const char *TiXmlBase::SkipWhiteSpace(const char *p, int encoding)
{
    if (!p || !*p)
        return 0;
    if (encoding == 1)
    {
        while (*p)
        {
            const unsigned char c = (unsigned char)*p;
            if (c == 0xef && (unsigned char)p[1] == 0xbb && (unsigned char)p[2] == 0xbf)
                p += 3;
            else if (c == 0xef && (unsigned char)p[1] == 0xbf && (unsigned char)p[2] == 0xbe)
                p += 3;
            else if (c == 0xef && (unsigned char)p[1] == 0xbf && (unsigned char)p[2] == 0xbf)
                p += 3;
            else if (isspace(c) || c == '\n' || c == '\r' || *p == '\n' || *p == '\r')
                ++p;
            else
                break;
        }
    }
    else
    {
        unsigned char c;
        while (((c = (unsigned char)*p) && (isspace(c) || c == '\n' || c == '\r')) || *p == '\n' || *p == '\r')
            ++p;
    }
    return p;
}
