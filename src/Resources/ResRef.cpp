#include "ResRef.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

namespace ECBase
{
}

struct ResRefBlock32
{
    int w[8];
};

// From src/Resources/0x00A29E50_ResRef_ResRef.cpp
// FUNCTION: 0x00A29E50
ResRef::ResRef()
{
    int *p = (int *)((char *)this + 0x21);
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
void *ResRef::Set(const char *name, unsigned char length)
{
    if (name != 0)
    {
        if (length >= 0x20)
        {
            length = 0x20;
        }
        unsigned char count = (unsigned char)(0x20 - length);
        memset((char *)this + (0x41 - count), 0, count);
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
void ResRef::ToString(void *outString)
{
    char buf[0x21];
    *(ResRefBlock32 *)buf = *(ResRefBlock32 *)((char *)this + 0x21);
    buf[0x20] = 0;
    ((ECBase::ECString *)outString)->Assign(buf);
}

// From src/Resources/0x00A29F30_ResRef_GetBuffer.cpp
// FUNCTION: 0x00A29F30
char *ResRef::GetBuffer()
{
    return f;
}

// From src/Resources/0x00A29F40_ResRef_ToCString.cpp
// FUNCTION: 0x00A29F40
char *ResRef::ToCString()
{
    *(ResRefBlock32 *)this = *(ResRefBlock32 *)((char *)this + 0x21);
    unk20 = 0;
    return (char *)this;
}
