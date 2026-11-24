#include "Gff4/Template.h"

namespace {
}

class ItemLocation {
public:
    static void __cdecl AddItemListToSchema(void* schema_builder, unsigned int field_id, unsigned int unused);
};

class ListItemLocation {
public:
    static void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused);
};

// FUNCTION: 0x007CAC90
void __cdecl ListItemLocation::AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused)
{
    ItemLocation::AddItemListToSchema(tmpl, listLabel, unused);
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*SchemaAddFieldMethod)(unsigned int, Gff4::FieldType);
    (reinterpret_cast<Gff4::Template*>(tmpl)->*reinterpret_cast<SchemaAddFieldMethod>(static_cast<AddFieldMethod>(&Gff4::Template::AddField)))(0x3f62, Gff4::FieldType(5));
}
