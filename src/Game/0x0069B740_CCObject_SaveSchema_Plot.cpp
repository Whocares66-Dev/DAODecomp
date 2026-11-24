// Candidate for 0x0069B740 CCObject::SaveSchema_Plot. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Supply the inline constructors omitted from the verified declaration.
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    static void SaveSchema_Plot(void* builder, int unused);
};

// FUNCTION: 0x0069B740
void CCObject::SaveSchema_Plot(void* builder, int unused)
{
    static_cast<Gff4::Template*>(builder)->AddField(0x3f7a, Gff4::FieldType());
}
