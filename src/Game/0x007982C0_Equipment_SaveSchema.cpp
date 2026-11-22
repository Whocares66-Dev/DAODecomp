#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

struct ItemLocation {
    static void AddItemListToSchema(void* schema_builder, int itemListField, unsigned int fieldId);
};

class Equipment {
public:
    static void SaveSchema(void* builder, int itemListField);
};

// FUNCTION: 0x007982C0
void Equipment::SaveSchema(void* builder, int itemListField)
{
    Gff4::Template* t = static_cast<Gff4::Template*>(builder);
    typedef void (Gff4::Template::*AddFieldFn)(unsigned int, Gff4::TypeWord);
    (t->*reinterpret_cast<AddFieldFn>(static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(&Gff4::Template::AddField)))(0x3f5a, 4);
    ItemLocation::AddItemListToSchema(builder, itemListField, 0x3f5b);
}
