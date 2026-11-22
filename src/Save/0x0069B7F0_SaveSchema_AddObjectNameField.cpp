// Candidate for 0x0069B7F0 SaveSchema::AddObjectNameField. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class SaveSchema {
public:
    static void AddObjectNameField(void* builder);
};

// FUNCTION: 0x0069B7F0
void SaveSchema::AddObjectNameField(void* builder)
{
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*TypeWordMethod)(unsigned int, Gff4::TypeWord);
    TypeWordMethod addField = reinterpret_cast<TypeWordMethod>(
        static_cast<FieldMethod>(&Gff4::Template::AddField));
    (((Gff4::Template*)builder)->*addField)(0x3f7f, Gff4::TypeWord(0x11));
}
