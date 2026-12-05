#include "PCH/FaceFXPCH.h"
#include <string.h>
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "OC3Ent/Face/FxArchive.h"

// FUNCTION: 0x0084C8D0
OC3Ent::Face::FxString::FxString(unsigned reserve) : buf(reserve == 0 ? 0 : reserve + 1)
{
}

// FUNCTION: 0x0084C930
OC3Ent::Face::FxString::FxString(const char *__restrict str, unsigned int len)
{
    if (str)
    {
        if (len == 0xFFFFFFFF)
        {
            len = strlen(str);
        }
        if (len)
        {
            FxArrayBase<char> temp(len + 1);
            memcpy(temp.data, str, len);
            temp.length = len;
            buf.Swap(temp);
            buf.data[buf.length] = 0;
        }
    }
}

// FUNCTION: 0x0084CA40
OC3Ent::Face::FxString OC3Ent::Face::FxString::Substring(unsigned int pos, unsigned int count)
{
    if (pos < buf.length)
    {
        if (count == 0xFFFFFFFF)
            count = buf.length - pos;
        return FxString(buf.data + pos, count);
    }
    else
    {
        return FxString(0);
    }
}

// FUNCTION: 0x0084CA90
OC3Ent::Face::FxWString OC3Ent::Face::FxString::ToWide()
{
    if (buf.data == 0)
    {
        void *p = OC3Ent::Face::FxAlloc(0x10);
        void *old = buf.data;
        buf.data = (char *)p;
        unsigned int oldSize = buf.size;
        buf.size = 0x10;
        *(volatile int *)&buf.length = 0;
        OC3Ent::Face::FxFree(old, oldSize);
    }
    ((char *)buf.data)[buf.length] = 0;
    return FxWString((const char *)buf.data);
}
