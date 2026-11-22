// Candidate for 0x0069B760 CCObject::SaveSchema_IsPlotGiver. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    static void SaveSchema_IsPlotGiver(Gff4::Template* builder, int unused);
};

// FUNCTION: 0x0069B760
void CCObject::SaveSchema_IsPlotGiver(Gff4::Template* builder, int unused)
{
    typedef void (Gff4::Template::*AddFieldWord)(unsigned int, Gff4::TypeWord);
    (builder->*reinterpret_cast<AddFieldWord>(
        static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(
            &Gff4::Template::AddField)))(0x4047, Gff4::TypeWord(0));
}
