// Candidate for 0x0069B6A0 CCObject::SaveSchema_TemplateResRef. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

namespace {
struct SaveFieldType : Gff4::FieldType {
    explicit SaveFieldType(unsigned int word) { value = word; }
    SaveFieldType(const SaveFieldType& other) { value = other.value; }
};
}

class CCObject {
public:
    static void SaveSchema_TemplateResRef(void* builder, int unused);
};

// FUNCTION: 0x0069B6A0
void CCObject::SaveSchema_TemplateResRef(void* builder, int unused)
{
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddSaveField)(unsigned int, SaveFieldType);
    AddField addField = &Gff4::Template::AddField;
    Gff4::Template* schema = static_cast<Gff4::Template*>(builder);
    (schema->*reinterpret_cast<AddSaveField>(addField))(3, SaveFieldType(0xe));
}
