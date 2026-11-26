#include "TiXmlAttributeSet.h"
#include "TiXmlAttribute.h"

// From src/ThirdParty_TinyXML/0x004B58D0_TiXmlAttributeSet_Add.cpp
// FUNCTION: 0x004B58D0
void TiXmlAttributeSet::Add(TiXmlAttribute* addMe)
{
    addMe->next = &sentinel;
    addMe->prev = sentinel.prev;
    sentinel.prev->next = addMe;
    sentinel.prev = addMe;
}
