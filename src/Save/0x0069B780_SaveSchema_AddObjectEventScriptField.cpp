#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"

class SaveSchema {
public:
    static void AddObjectEventScriptField(void* builder);
};

// FUNCTION: 0x0069B780
void SaveSchema::AddObjectEventScriptField(void* builder)
{
    // This call constructs the type word directly in the outgoing argument slot.
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWordMethod)(unsigned int, Gff4::TypeWord);
    AddTypeWordMethod addField = reinterpret_cast<AddTypeWordMethod>(
        static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (static_cast<Gff4::Template*>(builder)->*addField)(0x3f5d, Gff4::TypeWord(0xe));
}
