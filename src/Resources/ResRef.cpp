#include "PCH/ResourcesPCH.h"
#include "ResRef.h"
#include "ECBase/ECString.h"
#include <string.h>

// FUNCTION: 0x00A29E50
ResRef::ResRef()
{
    memset(name, 0, sizeof(name));
}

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

ResRef::ResRef(const char *name, unsigned char length)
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
        return;
    }
    memset(this->name, 0, sizeof(this->name));
}

// FUNCTION: 0x00A29EE0
void ResRef::ToString(ECBase::ECString *outString) const
{
    char buf[0x21];
    memcpy(buf, name, 0x20);
    buf[0x20] = 0;
    outString->Assign(buf);
}

// FUNCTION: 0x00A29F30
char *ResRef::GetBuffer()
{
    return name;
}

// FUNCTION: 0x00A29F40
char *ResRef::ToCString() const
{
    memcpy(cstring, name, 0x20);
    terminator = 0;
    return cstring;
}
