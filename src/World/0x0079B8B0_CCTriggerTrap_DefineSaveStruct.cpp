#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
struct FieldTypeArgument : Gff4::FieldType {
    FieldTypeArgument(unsigned int word) { value = word; }
    FieldTypeArgument(const FieldTypeArgument& other) { value = other.value; }
};

class CCTrigger {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

class CCTriggerTrap : public CCTrigger {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

// FUNCTION: 0x0079B8B0
void CCTriggerTrap::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    Gff4::Template* t = (Gff4::Template*)templ;
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddFieldArgumentMethod)(unsigned int, FieldTypeArgument);
    AddFieldArgumentMethod addField = reinterpret_cast<AddFieldArgumentMethod>(
        static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (t->*addField)(0x3ee7, FieldTypeArgument(0));
    (t->*addField)(0x3ee8, FieldTypeArgument(0));
    (t->*addField)(0x3ee9, FieldTypeArgument(5));
    (t->*addField)(0x3eea, FieldTypeArgument(5));
    (t->*addField)(0x3eeb, FieldTypeArgument(5));
}
