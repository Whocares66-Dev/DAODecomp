#include "NXU/TiXmlAttributeSet.h"

namespace NXU
{
inline bool operator==(const TiXmlString &a, const TiXmlString &b)
{
    return a.length() == b.length() && strcmp(a.data(), b.data()) == 0;
}
} // namespace NXU

// From src/ThirdParty_PhysX/0x008D61E0_NXU_TiXmlAttributeSet_Remove.cpp
// FUNCTION: 0x008D61E0
void NXU::TiXmlAttributeSet::Remove(TiXmlAttribute *attribute)
{
    for (TiXmlAttribute *node = sentinel.next; node != &sentinel; node = node->next)
    {
        if (node == attribute)
        {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            node->next = 0;
            node->prev = 0;
            return;
        }
    }
}

// From src/ThirdParty_PhysX/0x008D6220_NXU_TiXmlAttributeSet_Find.cpp
// FUNCTION: 0x008D6220
NXU::TiXmlAttribute *NXU::TiXmlAttributeSet::Find(const TiXmlString &name) const
{
    for (TiXmlAttribute *node = sentinel.next; node != (const TiXmlAttribute *)this; node = node->next)
    {
        if (node->name == name)
        {
            return node;
        }
    }
    return 0;
}

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

namespace NXU
{
const char *EnumToString(NxSoftBodyAttachmentFlag value);
}

// From src/ThirdParty_PhysX/0x0089EF50_NXU_EnumToString.cpp
// FUNCTION: 0x0089EF50 NXU::EnumToString
const char *NXU::EnumToString(NxSoftBodyAttachmentFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_SOFTBODY_ATTACHMENT_TWOWAY";
        break;
    case 2:
        return "NX_SOFTBODY_ATTACHMENT_TEARABLE";
    }
    return result;
}
