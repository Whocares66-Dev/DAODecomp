#include "PCH/ResourcesPCH.h"
#include "CResRef.h"
#include <string.h>
#include <wchar.h>

int __cdecl tolower(int c);

struct CResRefBlock32
{
    int w[8];
};

// From src/Resources/0x00A29E50_CResRef_ResRef.cpp
// FUNCTION: 0x00A29E50
CResRef::CResRef()
{
    int *p = (int *)name;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
}

// From src/Resources/0x00A29E70_CResRef_Set.cpp
// FUNCTION: 0x00A29E70
CResRef *CResRef::Set(const char *name, unsigned char length)
{
    if (name != 0)
    {
        if (length >= 0x20)
        {
            length = 0x20;
        }
        unsigned char count = (unsigned char)(0x20 - length);
        memset(this->name + (0x20 - count), 0, count);
        memcpy(this->name, name, 0x20 - count);
        return this;
    }
    for (int i = 0; i < 0x20; i++)
    {
        this->name[i] = 0;
    }
    return this;
}

// From src/Resources/0x00A29EE0_CResRef_ToString.cpp
// FUNCTION: 0x00A29EE0
void CResRef::ToString(ECBase::ECString *outString)
{
    char buf[0x21];
    *(CResRefBlock32 *)buf = *(CResRefBlock32 *)name;
    buf[0x20] = 0;
    outString->Assign(buf);
}

// From src/Resources/0x00A29F30_CResRef_GetBuffer.cpp
// FUNCTION: 0x00A29F30
char *CResRef::GetBuffer()
{
    return name;
}

// From src/Resources/0x00A29F40_CResRef_ToCString.cpp
// FUNCTION: 0x00A29F40
char *CResRef::ToCString()
{
    *(CResRefBlock32 *)this = *(CResRefBlock32 *)name;
    unk20 = 0;
    return (char *)this;
}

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
        int a = tolower((int)name[i]);
        int b = tolower((int)(unsigned char)this->name[i]);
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
    char *p = name;
    int off = (const char *)&src - (const char *)this;
    int n = 0x20;
    do
    {
        *p = (char)tolower((unsigned char)p[off]);
        ++p;
        --n;
    } while (n != 0);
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
            int c = tolower((int)name[i]);
            this->name[i] = (char)c;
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
        int len = (int)wcslen(name);
        unsigned i = 0;
        do
        {
            if (i >= (unsigned)len)
            {
                break;
            }
            this->name[i] = (char)tolower((int)(char)name[i]);
            i++;
        } while (i < 0x20);
    }
    return *this;
}

// From src/Resources/0x00A2A1C0_CResRef_FromCString.cpp
// FUNCTION: 0x00A2A1C0
void *CResRef::FromCString(char *name)
{
    SetFromCString(name);
    return this;
}

// From src/Resources/0x00A2A1E0_CResRef_FromWideCString.cpp
// FUNCTION: 0x00A2A1E0
CResRef *CResRef::FromWideCString(unsigned short *name)
{
    SetFromWideCString((const wchar_t *)name);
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
    unsigned len = (unsigned)name.size();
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
            if (i <= (unsigned)name.size())
            {
                c = name[i];
            }
            else
            {
                c = 0;
            }
            int t = tolower((char)c);
            this->name[i] = (char)t;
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
int CResRef::EqualsWString(void *wstring)
{
    const ECBase::ECString *str = static_cast<const ECBase::ECString *>(wstring);
    ECBase::PoolCharString narrow = str->ToNarrow();
    unsigned len = (unsigned)str->size();
    unsigned n = (len + 1 > 0x20) ? 0x20 : len + 1;
    int r = memcmp(narrow.c_str(), (const unsigned char *)name, n);
    return r == 0;
}

// From src/Resources/0x00A2A3D0_CResRef_NotEqualsWString.cpp
// FUNCTION: 0x00A2A3D0
int CResRef::NotEqualsWString(void *wstring)
{
    return EqualsWString(wstring) == 0;
}
