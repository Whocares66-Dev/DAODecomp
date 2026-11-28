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
