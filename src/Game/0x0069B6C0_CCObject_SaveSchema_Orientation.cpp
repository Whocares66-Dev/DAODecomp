// Candidate for 0x0069B6C0 CCObject::SaveSchema_Orientation.

#include "CCObject.h"
#include "Gff4/Template.h"

// FUNCTION: 0x0069B6C0
void CCObject::SaveSchema_Orientation(void* builder, int unused)
{
    static_cast<Gff4::Template*>(builder)->AddField(5, Gff4::FieldType(0xd));
}
