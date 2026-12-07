#include "PCH/ResourcesPCH.h"
#include "ResRef.h"
#include "ECBase/ECString.h"
#include <string.h>

// From src/Resources/0x00A29E50_ResRef_ResRef.cpp
// FUNCTION: 0x00A29E50
ResRef::ResRef()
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

// From src/Resources/0x00A29E70_ResRef_Set.cpp
// FUNCTION: 0x00A29E70
ResRef *ResRef::Set(const char *name, unsigned char length)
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

// From src/Resources/0x00A29EE0_ResRef_ToString.cpp
// FUNCTION: 0x00A29EE0
void ResRef::ToString(ECBase::ECString *outString) const
{
    char buf[0x21];
    memcpy(buf, name, 0x20);
    buf[0x20] = 0;
    outString->Assign(buf);
}

// From src/Resources/0x00A29F30_ResRef_GetBuffer.cpp
// FUNCTION: 0x00A29F30
char *ResRef::GetBuffer()
{
    return f;
}

// From src/Resources/0x00A29F40_ResRef_ToCString.cpp
// FUNCTION: 0x00A29F40
char *ResRef::ToCString() const
{
    memcpy(cstring, name, 0x20);
    terminator = 0;
    return cstring;
}
