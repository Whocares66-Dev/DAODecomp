#include "CResRef.h"
#include <string.h>
#include <wchar.h>

int __cdecl tolower(int c);

class WString
{
  public:
    int unk0;
    union {
        unsigned short *ptr;
        unsigned short buf[8];
    };
    int length;
    unsigned capacity;
};

// From src/Resources/0x00A29F60_CResRef_IsNotEmpty.cpp
// FUNCTION: 0x00A29F60
int CResRef::IsNotEmpty() const
{
    return ((ResRef *)this)->name[0] != 0;
}

// From src/Resources/0x00A29F70_CResRef_GetLength.cpp
// FUNCTION: 0x00A29F70
unsigned char CResRef::GetLength() const
{
    unsigned char i = 0;
    do
    {
        if (((ResRef *)this)->name[i] == 0)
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
        int b = tolower((int)(unsigned char)((ResRef *)this)->name[i]);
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
int CResRef::Equals(void *other)
{
    return memcmp(((ResRef *)other)->name, ((ResRef *)this)->name, 0x20) == 0;
}

// From src/Resources/0x00A2A090_CResRef_CopyLowered.cpp
// FUNCTION: 0x00A2A090
CResRef CResRef::CopyLowered(const CResRef &src)
{
    char *p = (char *)this + 0x21;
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
    memset(((ResRef *)this)->name, 0, 0x20);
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
            ((ResRef *)this)->name[i] = (char)c;
            ++i;
        } while (i < 0x20);
    }
    return *this;
}

// From src/Resources/0x00A2A140_CResRef_SetFromWideCString.cpp
// FUNCTION: 0x00A2A140
CResRef CResRef::SetFromWideCString(const wchar_t *name)
{
    char *data = (char *)this;
    memset(data + 0x21, 0, 0x20);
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
            data[0x21 + i] = (char)tolower((int)(char)name[i]);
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
int CResRef::IsNotEqual(void *other)
{
    return !Equals(other);
}

// From src/Resources/0x00A2A220_CResRef_SetFromWString.cpp
// FUNCTION: 0x00A2A220
CResRef CResRef::SetFromWString(const ECBase::ECString &name)
{
    const WString *ws = (const WString *)&name;
    unsigned len = ws->length;
    memset(((ResRef *)this)->name, 0, 32);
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
            if (i <= (unsigned)ws->length)
            {
                const unsigned short *data = ws->capacity >= 8 ? ws->ptr : ws->buf;
                c = data[i];
            }
            else
            {
                c = 0;
            }
            int t = tolower((char)c);
            ((ResRef *)this)->name[i] = (char)t;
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
    int r = memcmp(narrow.c_str(), (const unsigned char *)this + 0x21, n);
    return r == 0;
}

// From src/Resources/0x00A2A3D0_CResRef_NotEqualsWString.cpp
// FUNCTION: 0x00A2A3D0
int CResRef::NotEqualsWString(void *wstring)
{
    return EqualsWString(wstring) == 0;
}
