// Candidate for 0x007CA4B0 Money::SaveSchema. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class Money {
public:
    static void SaveSchema(void* saveTemplate);
};

// FUNCTION: 0x007CA4B0
void Money::SaveSchema(void* saveTemplate)
{
    Gff4::Template* t = static_cast<Gff4::Template*>(saveTemplate);
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWord)(unsigned int, Gff4::TypeWord);
    (t->*reinterpret_cast<AddTypeWord>(static_cast<AddField>(&Gff4::Template::AddField)))(0x3f54, 5);
}
