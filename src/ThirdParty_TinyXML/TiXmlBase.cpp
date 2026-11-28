#include <string.h>
#include "TiXmlString.h"     // verified class header (tools/adopt.py)
#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)

int FUN_004B5940(char *buf, unsigned size, const char *fmt, ...);

class TiXmlBase
{
  public:
    struct Entity
    {
        const char *str;
        unsigned int strLength;
        char chr;
    };
    static Entity entity[5];
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
    static void EncodeString(const TiXmlString &str, TiXmlString *outString);
};

static __forceinline void AppendChar(TiXmlString *str, char c)
{
    str->append(&c, 1);
}

int FUN_004B7120(int c, int encoding);
int FUN_004B7140(int c, int encoding);

extern char DAT_00adff52[];

namespace NXU
{

class TiXmlBase
{
  public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
    static const char *ReadName(const char *p, TiXmlString *name, int encoding);
};

} // namespace NXU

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
const char *NXU::TiXmlBase::ReadName(const char *p, NXU::TiXmlString *name, int encoding)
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
