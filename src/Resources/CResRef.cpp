#include "PCH/ResourcesPCH.h"
#include "CResRef.h"
#include <ctype.h>
#include <string.h>
#include <wchar.h>

// From src/Resources/0x00A29F60_CResRef_IsNotEmpty.cpp
// FUNCTION: 0x00A29F60
int CResRef::IsNotEmpty() const
{
    return name[0] != 0;
}

// From src/Resources/0x00A29F70_CResRef_GetLength.cpp
// FUNCTION: 0x00A29F70
unsigned char CResRef::GetLength() const
{
    unsigned char i = 0;
    do
    {
        if (name[i] == 0)
        {
            break;
        }
        ++i;
    } while (i < 0x20);
    return i;
}

// From src/Resources/0x00A29F90_CResRef_IsNotEqualNoCase.cpp
// FUNCTION: 0x00A29F90
int CResRef::IsNotEqualNoCase(char *name)
{
    unsigned int i = 0;
    do
    {
        int a = tolower(name[i]);
        int b = tolower(static_cast<unsigned char>(this->name[i]));
        if (a != b)
        {
            return 1;
        }
        if (a == 0)
        {
            break;
        }
        ++i;
    } while (i < 0x20);
    return 0;
}

// From src/Resources/0x00A29FE0_CResRef_Equals.cpp
// FUNCTION: 0x00A29FE0
int CResRef::Equals(const CResRef *other)
{
    return memcmp(other->name, name, 0x20) == 0;
}

// From src/Resources/0x00A2A090_CResRef_CopyLowered.cpp
// FUNCTION: 0x00A2A090
CResRef CResRef::CopyLowered(const CResRef &src)
{
    for (unsigned i = 0; i < sizeof(name); ++i)
    {
        name[i] = static_cast<char>(tolower(static_cast<unsigned char>(src.name[i])));
    }
    return *this;
}

// From src/Resources/0x00A2A0D0_CResRef_SetFromCString.cpp
// FUNCTION: 0x00A2A0D0
CResRef CResRef::SetFromCString(const char *name)
{
    memset(this->name, 0, 0x20);
    if (name != 0)
    {
        unsigned i = 0;
        do
        {
            if (name[i] == 0)
            {
                break;
            }
            int c = tolower(name[i]);
            this->name[i] = static_cast<char>(c);
            ++i;
        } while (i < 0x20);
    }
    return *this;
}

// From src/Resources/0x00A2A140_CResRef_SetFromWideCString.cpp
// FUNCTION: 0x00A2A140
CResRef CResRef::SetFromWideCString(const wchar_t *name)
{
    memset(this->name, 0, 0x20);
    if (name != 0)
    {
        size_t len = wcslen(name);
        unsigned i = 0;
        do
        {
            if (i >= len)
            {
                break;
            }
            this->name[i] = static_cast<char>(tolower(static_cast<char>(name[i])));
            i++;
        } while (i < 0x20);
    }
    return *this;
}

// From src/Resources/0x00A2A1C0_CResRef_FromCString.cpp
// FUNCTION: 0x00A2A1C0
CResRef *CResRef::FromCString(const char *name)
{
    SetFromCString(name);
    return this;
}

// From src/Resources/0x00A2A1E0_CResRef_FromWideCString.cpp
// FUNCTION: 0x00A2A1E0
CResRef *CResRef::FromWideCString(const wchar_t *name)
{
    SetFromWideCString(name);
    return this;
}

// From src/Resources/0x00A2A200_CResRef_IsNotEqual.cpp
// FUNCTION: 0x00A2A200
int CResRef::IsNotEqual(const CResRef *other)
{
    return !Equals(other);
}

// From src/Resources/0x00A2A220_CResRef_SetFromWString.cpp
// FUNCTION: 0x00A2A220
CResRef CResRef::SetFromWString(const ECBase::ECString &name)
{
    unsigned len = name.size();
    memset(this->name, 0, 32);
    if (len > 0)
    {
        unsigned i = 0;
        for (;;)
        {
            unsigned lim = len > 0x20 ? 0x20 : len;
            if (i >= lim)
            {
                break;
            }
            unsigned short c;
            if (i <= name.size())
            {
                c = name[i];
            }
            else
            {
                c = 0;
            }
            int t = tolower(static_cast<char>(c));
            this->name[i] = static_cast<char>(t);
            ++i;
        }
    }
    return *this;
}

// From src/Resources/0x00A2A2B0_CResRef_FromWString.cpp
// FUNCTION: 0x00A2A2B0
CResRef::CResRef(const ECBase::ECString &name)
{
    SetFromWString(name);
}

// From src/Resources/0x00A2A2D0_CResRef_EqualsWString.cpp
// FUNCTION: 0x00A2A2D0
int CResRef::EqualsWString(ECBase::ECString *wstring)
{
    const ECBase::ECString *str = wstring;
    ECBase::PoolCharString narrow = str->ToNarrow();
    unsigned len = str->size();
    unsigned n = (len + 1 > 0x20) ? 0x20 : len + 1;
    int r = memcmp(narrow.c_str(), name, n);
    return r == 0;
}

// From src/Resources/0x00A2A3D0_CResRef_NotEqualsWString.cpp
// FUNCTION: 0x00A2A3D0
int CResRef::NotEqualsWString(ECBase::ECString *wstring)
{
    return EqualsWString(wstring) == 0;
}
