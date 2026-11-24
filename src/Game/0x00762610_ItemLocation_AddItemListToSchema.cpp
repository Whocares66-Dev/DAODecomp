#include "CCItem.h"
#include <string.h>
#include "Gff4/RootedFile.h"
// The schema header's vector specialization is a separate legacy layout.
#include "Gff4/Template.h"




__forceinline void AddListField(Gff4::Template* schema, Gff4::RootedFile* file, Gff4::Template* t, unsigned int id) {
    typedef void (Gff4::Template::*AddFieldFn)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddWordFn)(unsigned int, Gff4::TypeWord);
    AddFieldFn add = &Gff4::Template::AddField;
    (schema->*reinterpret_cast<AddWordFn>(add))(id, file->AddTemplate(t) | 0xc0000000);
}

// FUNCTION: 0x00762610
void ItemLocation::AddItemListToSchema(Gff4::Template* schema, Gff4::RootedFile* file, unsigned int id)
{
    Gff4::Template t(0x314c5449);
    CCItem::SaveSchema(&t, file);
    AddListField(schema, file, &t, id);
}
