// Candidate for 0x0069B6C0 CCObject::SaveSchema_Orientation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    static void SaveSchema_Orientation(Gff4::Template* builder, int unused);
};

// FUNCTION: 0x0069B6C0
void CCObject::SaveSchema_Orientation(Gff4::Template* builder, int unused)
{
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWord)(unsigned int, Gff4::TypeWord);
    AddField addField = &Gff4::Template::AddField;
    (builder->*reinterpret_cast<AddTypeWord>(addField))(5, Gff4::TypeWord(0xd));
}
