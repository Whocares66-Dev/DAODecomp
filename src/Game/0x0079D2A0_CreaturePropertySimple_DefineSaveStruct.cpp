#include "Gff4/Template.h"

#include "CreatureProperty.h"

class CreaturePropertySimple {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

// FUNCTION: 0x0079D2A0
void CreaturePropertySimple::DefineSaveStruct(void* templ, void* registry)
{
    // This call site passes the registry as an additional cdecl argument.
    reinterpret_cast<void (__cdecl *)(Gff4::Template*, void*)>(
        &CreatureProperty::DefineSaveStruct)((Gff4::Template*)templ, registry);
    reinterpret_cast<Gff4::Template*>(templ)->AddField(0x3fac, Gff4::FieldType(8));
}
