#include "NXU/TiXmlBase.h"

// From src/ThirdParty_PhysX/0x008D63E0_NXU_TiXmlBase_PutString.cpp
#include <string.h>
#include <ctype.h>

int FUN_004B5940(char *buf, unsigned size, const char *fmt, ...);

static __forceinline void AppendCharacter(NXU::TiXmlString *str, char c)
{
    str->append(&c, 1);
}

// From src/ThirdParty_PhysX/0x008DE5A0_NXU_TiXmlBase_ReadName.cpp
#include <ctype.h>

// FUNCTION: 0x004B7120
int NXU::TiXmlBase::IsAlpha(unsigned char anyByte, int encoding)
{
    if (anyByte < 127)
        return isalpha(anyByte);
    return 1;
}

// FUNCTION: 0x004B7140
int NXU::TiXmlBase::IsAlphaNum(unsigned char anyByte, int encoding)
{
    if (anyByte < 127)
        return isalnum(anyByte);
    return 1;
}

// The ASCII/UTF-8 character tests the name reader uses: the C library's test for a
// byte below 0x7f, true for every other byte.
// FUNCTION: 0x004B7120
int FUN_004B7120(int c, int)
{
    unsigned char byte = (unsigned char)c;
    if (byte < 0x7f)
        return isalpha(byte);
    return 1;
}

// FUNCTION: 0x004B7140
int FUN_004B7140(int c, int)
{
    unsigned char byte = (unsigned char)c;
    if (byte < 0x7f)
        return isalnum(byte);
    return 1;
}

// FUNCTION: 0x008DE5A0
const char *NXU::TiXmlBase::ReadName(const char *p, NXU::TiXmlString *name, int encoding)
{
    name->assign("", 0);
    name->reserve(0x20);
    if (p)
    {
        int c0 = (unsigned char)*p;
        if ((char)c0 != 0 && (IsAlpha(c0, encoding) || *p == '_'))
        {
            do
            {
                int c = (unsigned char)*p;
                if ((char)c == 0)
                {
                    return p;
                }
                if (IsAlphaNum(c, encoding) == 0 && *p != '_' && *p != '-' && *p != '.' && *p != ':')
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

