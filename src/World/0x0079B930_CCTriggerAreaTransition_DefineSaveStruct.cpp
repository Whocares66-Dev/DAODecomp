#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
class CCTrigger {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
};

class CCTriggerAreaTransition {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
};

struct FieldTypeValue : Gff4::FieldType {
    FieldTypeValue(unsigned int v) { value = v; }
    FieldTypeValue(const FieldTypeValue& other) { value = other.value; }
};



// FUNCTION: 0x0079B930
void __cdecl CCTriggerAreaTransition::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*ConstructedFieldMethod)(unsigned int, FieldTypeValue);
    AddFieldMethod addField = &Gff4::Template::AddField;
    (((Gff4::Template*)templ)->*reinterpret_cast<ConstructedFieldMethod>(addField))(0x3eee, FieldTypeValue(5));
}
