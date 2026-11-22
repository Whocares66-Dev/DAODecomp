#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

// The legacy word has the same 32-bit representation as FieldType, but its
// non-trivial copy construction preserves the original outgoing argument code.
typedef void (Gff4::Template::*SchemaAddField)(unsigned int, Gff4::TypeWord);
#define ADD_SCHEMA_FIELD(id, word) \
    (schema->*reinterpret_cast<SchemaAddField>( \
        static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>( \
            &Gff4::Template::AddField)))(id, word)

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_TemplateResRef(void* builder, int unused);
    static void __cdecl SaveSchema_Plot(void* builder, int unused);
    static void __cdecl SaveSchema_ScriptVarTable(void* builder, int unused);
    static void __cdecl SaveSchema_EffectList(void* builder, int unused);
};

class CCItem {
public:
    static void __cdecl SaveSchema(Gff4::Template* schema, void* arg2);
};

// FUNCTION: 0x007570F0
void __cdecl CCItem::SaveSchema(Gff4::Template* schema, void* arg2)
{
    CCObject::SaveSchema_IdTagPosition(schema, (int)arg2);
    CCObject::SaveSchema_TemplateResRef(schema, (int)arg2);
    CCObject::SaveSchema_Plot(schema, (int)arg2);
    CCObject::SaveSchema_ScriptVarTable(schema, (int)arg2);
    CCObject::SaveSchema_EffectList(schema, (int)arg2);
    ADD_SCHEMA_FIELD(0x3f60, 0);
    ADD_SCHEMA_FIELD(0x3f67, 0);
    ADD_SCHEMA_FIELD(0x3ea, 5);
    ADD_SCHEMA_FIELD(0x3f3, 4);
    ADD_SCHEMA_FIELD(0x3fc, 5);
    ADD_SCHEMA_FIELD(0x3f5, 0x80000005);
    ADD_SCHEMA_FIELD(0x3f6, 0x80000005);
    ADD_SCHEMA_FIELD(0x3f7, 0x80000005);
    ADD_SCHEMA_FIELD(0x3fa, 0x80000005);
    ADD_SCHEMA_FIELD(0x3f69, 5);
    ADD_SCHEMA_FIELD(0x3f6a, 4);
    ADD_SCHEMA_FIELD(0x3fb, 0x8000000e);
    ADD_SCHEMA_FIELD(0x3f61, 0);
    ADD_SCHEMA_FIELD(0x3fd, 5);
    ADD_SCHEMA_FIELD(0x3e9, 5);
    ADD_SCHEMA_FIELD(0x3f64, 0);
    ADD_SCHEMA_FIELD(0x3f65, 0);
    ADD_SCHEMA_FIELD(0x3f66, 5);
    ADD_SCHEMA_FIELD(0x3f68, 0);
    ADD_SCHEMA_FIELD(0x3f6d, 0);
}
#undef ADD_SCHEMA_FIELD
