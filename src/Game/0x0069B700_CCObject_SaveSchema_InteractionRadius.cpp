// Candidate for 0x0069B700 CCObject::SaveSchema_InteractionRadius. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// The original constructs the by-value field type in the outgoing argument slot.
#define Flag() HasFieldFlag() const; \
    FieldType(unsigned int word) : value(word) {} \
    FieldType(const FieldType& other) : value(other.value) {} \
    bool Flag()
#include "Gff4/Template.h"
#undef Flag


class CCObject {
public:
    static void SaveSchema_InteractionRadius(void* builder, int unused);
};

// FUNCTION: 0x0069B700
void CCObject::SaveSchema_InteractionRadius(void* builder, int unused)
{
    static_cast<Gff4::Template*>(builder)->AddField(0x3f86, Gff4::FieldType(8));
}
