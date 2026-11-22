// Candidate for 0x0069B6E0 CCObject::SaveSchema_Active. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)


class CCObject {
public:
    static void SaveSchema_Active(void* builder, int unused);
};

// FUNCTION: 0x0069B6E0
void CCObject::SaveSchema_Active(void* builder, int unused)
{
    // TypeWord supplies the converting constructor for the packed field word.
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWord)(unsigned int, Gff4::TypeWord);
    AddField addField = &Gff4::Template::AddField;
    (static_cast<Gff4::Template*>(builder)->*reinterpret_cast<AddTypeWord>(addField))(
        0x3f49, Gff4::TypeWord(0));
}
// (end)
