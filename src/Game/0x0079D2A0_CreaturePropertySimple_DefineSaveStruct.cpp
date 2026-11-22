#include "Gff4/Template.h"

// Isolate the legacy helper declarations embedded in CreatureProperty.h from
// the canonical Gff4 and standard-library declarations.
#define Gff4 CreaturePropertyGff4
#define wstring CreaturePropertyWstring
#define vector CreaturePropertyVector
#include "CreatureProperty.h"
#undef vector
#undef wstring
#undef Gff4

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
    typedef void (Gff4::Template::*AddFieldFn)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*LegacyAddFieldFn)(unsigned int, CreaturePropertyGff4::FieldType);
    (reinterpret_cast<Gff4::Template*>(templ)->*reinterpret_cast<LegacyAddFieldFn>(
        static_cast<AddFieldFn>(&Gff4::Template::AddField)))(0x3fac, CreaturePropertyGff4::FieldType(8));
}
