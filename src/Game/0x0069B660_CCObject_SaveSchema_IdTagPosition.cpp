#include "SmartData/Attribute.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
};

// FUNCTION: 0x0069B660
void __cdecl CCObject::SaveSchema_IdTagPosition(void* builder, int arg2)
{
    typedef void (__cdecl *DefineObjectIdField)(void*, int);
    reinterpret_cast<DefineObjectIdField>(&CGameObject::DefineObjectIdField)(builder, arg2);
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWord)(unsigned int, Gff4::TypeWord);
    AddField addField = &Gff4::Template::AddField;
    Gff4::Template* schema = static_cast<Gff4::Template*>(builder);
    (schema->*reinterpret_cast<AddTypeWord>(addField))(0x3f5e, Gff4::TypeWord(0xe));
    (schema->*reinterpret_cast<AddTypeWord>(addField))(4, Gff4::TypeWord(0xa));
}
