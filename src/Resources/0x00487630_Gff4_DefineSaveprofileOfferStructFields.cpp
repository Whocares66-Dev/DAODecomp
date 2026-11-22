#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

// FUNCTION: 0x00487630
void __stdcall DefineSaveprofileOfferStructFields(Template* builder, void* file)
{
    typedef void (Template::*AddFieldMethod)(unsigned int, FieldType);
    typedef void (Template::*AddTypeWordMethod)(unsigned int, TypeWord);
    AddTypeWordMethod addField = reinterpret_cast<AddTypeWordMethod>(
        static_cast<AddFieldMethod>(&Template::AddField));
    (builder->*addField)(0x65f6, TypeWord(0xe));
    (builder->*addField)(0x65f7, TypeWord(0));
}
}
