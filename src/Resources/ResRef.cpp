#include "PCH/ResourcesPCH.h"
#include "ResRef.h"
#include "ECBase/ECString.h"
#include <string.h>

// From src/Resources/0x00A29E50_ResRef_ResRef.cpp
// FUNCTION: 0x00A29E50
ResRef::ResRef()
{
    memset(name, 0, sizeof(name));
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
    memset(this->name, 0, sizeof(this->name));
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
    return name;
}

// From src/Resources/0x00A29F40_ResRef_ToCString.cpp
// FUNCTION: 0x00A29F40
char *ResRef::ToCString() const
{
    memcpy(cstring, name, 0x20);
    terminator = 0;
    return cstring;
}
