#include "NXU/TiXmlBase.h"

// From src/ThirdParty_PhysX/0x008D63E0_NXU_TiXmlBase_PutString.cpp
#include <string.h>

int FUN_004B5940(char *buf, unsigned size, const char *fmt, ...);

static __forceinline void AppendCharacter(NXU::TiXmlString *str, char c)
{
    str->append(&c, 1);
}

// FUNCTION: 0x008D63E0
void NXU::TiXmlBase::PutString(const TiXmlString &str, TiXmlString *outString)
{
    int i = 0;
    while (i < (int)str.length())
    {
        unsigned char c = (unsigned char)str.data()[i];
        if (c == '&' && i < ((int)str.length() - 2) && str.data()[i + 1] == '#' && str.data()[i + 2] == 'x')
        {
            while (i < (int)str.length() - 1)
            {
                outString->append(str.data() + i, 1);
                ++i;
                if (str.data()[i] == ';')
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
            AppendCharacter(outString, (char)c);
            ++i;
        }
    }
}

// From src/ThirdParty_PhysX/0x008D71C0_NXU_TiXmlBase_PutString.cpp
// FUNCTION: 0x008D71C0
void NXU::TiXmlBase::PutString(const TiXmlString &str, TiXmlString &out)
{
    TiXmlString tmp;
    PutString(str, &tmp);
    out.append(tmp.data(), tmp.length());
}

// From src/ThirdParty_PhysX/0x008DE5A0_NXU_TiXmlBase_ReadName.cpp
int FUN_004B7120(int c, int encoding);
int FUN_004B7140(int c, int encoding);

// FUNCTION: 0x008DE5A0
const char *NXU::TiXmlBase::ReadName(const char *p, NXU::TiXmlString *name, int encoding)
{
    name->assign("", 0);
    name->reserve(0x20);
    if (p)
    {
        int c0 = (unsigned char)*p;
        if ((char)c0 != 0 && (FUN_004B7120(c0, encoding) || *p == '_'))
        {
            do
            {
                int c = (unsigned char)*p;
                if ((char)c == 0)
                {
                    return p;
                }
                if (FUN_004B7140(c, encoding) == 0 && *p != '_' && *p != '-' && *p != '.' && *p != ':')
                {
                    break;
                }
                char ch = *p;
                name->append(&ch, 1);
                ++p;
            } while (p != 0);
            return p;
        }
    }
    return 0;
}

__declspec(noinline) inline NXU::TiXmlBase::TiXmlBase() : row(-1), col(-1), userData(0)
{
}

inline NXU::TiXmlBase::~TiXmlBase()
{
}

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

namespace NXU
{
const char *EnumToString(NxEmitterShape value);
}

// From src/ThirdParty_PhysX/0x0089E790_NXU_EnumToString.cpp
// FUNCTION: 0x0089E790 NXU::EnumToString
const char *NXU::EnumToString(NxEmitterShape value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_FE_RECTANGULAR";
        break;
    case 2:
        return "NX_FE_ELLIPSE";
    }
    return result;
}
