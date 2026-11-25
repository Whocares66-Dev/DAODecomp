#include "CCCreature.h"

// FUNCTION: 0x006A2170
void CCCreature::SetTag(void* tagValue)
{
    CCObject::SetTag(tagValue);
    tag.Set(tagText);
}