// Candidate for 0x0069B720 CCObject::SaveSchema_Immortal. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    static void SaveSchema_Immortal(Gff4::Template* builder, int unused);
};

// FUNCTION: 0x0069B720
void CCObject::SaveSchema_Immortal(Gff4::Template* builder, int unused)
{
    typedef void (Gff4::Template::*AddFieldWord)(unsigned int, Gff4::TypeWord);
    (builder->*reinterpret_cast<AddFieldWord>(
        static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(
            &Gff4::Template::AddField)))(0x3f5c, Gff4::TypeWord(0));
}
