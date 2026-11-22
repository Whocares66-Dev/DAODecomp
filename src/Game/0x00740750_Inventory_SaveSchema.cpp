#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class Backpack {
public:
    static void __cdecl SaveSchema(void* schema, void* arg2);
};

class Money {
public:
    static void __cdecl SaveSchema(void* schema, void* arg2);
};

class Inventory {
public:
    static void __cdecl DeclarePlotItemsField(void* a, void* b);
    static void __cdecl SaveSchema(Gff4::Template* schema, void* arg2);
};

// FUNCTION: 0x00740750
void __cdecl Inventory::SaveSchema(Gff4::Template* schema, void* arg2)
{
    Backpack::SaveSchema(schema, arg2);
    DeclarePlotItemsField(schema, arg2);
    Money::SaveSchema(schema, arg2);
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*TypeWordMethod)(unsigned int, Gff4::TypeWord);
    (schema->*reinterpret_cast<TypeWordMethod>(static_cast<FieldMethod>(&Gff4::Template::AddField)))(0x3f63, 0x80000005);
}
