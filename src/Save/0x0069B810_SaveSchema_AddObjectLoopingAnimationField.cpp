// Candidate for 0x0069B810 SaveSchema::AddObjectLoopingAnimationField. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

struct FieldTypeValue : Gff4::FieldType {
    FieldTypeValue(unsigned int v) { value = v; }
    FieldTypeValue(const FieldTypeValue& other) { value = other.value; }
};


class SaveSchema {
public:
    static void AddObjectLoopingAnimationField(void* builder);
};

// FUNCTION: 0x0069B810
void SaveSchema::AddObjectLoopingAnimationField(void* builder)
{
    // Preserve construction in the argument slot, as in the original ABI.
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddFieldValueMethod)(unsigned int, FieldTypeValue);
    AddFieldValueMethod addField = reinterpret_cast<AddFieldValueMethod>(
        static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (((Gff4::Template*)builder)->*addField)(0x3f80, FieldTypeValue(4));
}
