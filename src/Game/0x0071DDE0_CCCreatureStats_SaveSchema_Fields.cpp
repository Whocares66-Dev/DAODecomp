#include "Gff4/Template.h"

// Preserve the original non-trivial argument-copy convention at this call site.
struct FieldArgument {
    Gff4::FieldType type;
    FieldArgument(unsigned int value) { type.value = value; }
    FieldArgument(const FieldArgument& other) { type.value = other.type.value; }
};

namespace CreatureProperties {
    void __cdecl RegisterSaveStructs(void* registry, unsigned char flag);
}

class CCCreatureStats {
public:
    static void SaveSchema_Fields(void* builder, unsigned char flag);
};

// FUNCTION: 0x0071DDE0
void __cdecl CCCreatureStats::SaveSchema_Fields(void* builder, unsigned char flag) {
    CreatureProperties::RegisterSaveStructs(builder, flag);
    Gff4::Template* t = (Gff4::Template*)builder;
    typedef void (Gff4::Template::*AddField)(unsigned int, FieldArgument);
    AddField add = reinterpret_cast<AddField>(static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(&Gff4::Template::AddField));
    (t->*add)(0x3fb1, FieldArgument(0x80000004));
    (t->*add)(0x3fb2, FieldArgument(0x80000004));
    (t->*add)(0x3fb3, FieldArgument(0x80000004));
    (t->*add)(0x4054, FieldArgument(0x80000005));
}
