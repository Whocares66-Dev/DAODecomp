// Candidate for 0x0069B6A0 CCObject::SaveSchema_TemplateResRef. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct FieldType {
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};
class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
};
}

class CCObject {
public:
    static void SaveSchema_TemplateResRef(void* builder, int unused);
};

// FUNCTION: 0x0069B6A0
void CCObject::SaveSchema_TemplateResRef(void* builder, int unused)
{
    ((Gff4::Template*)builder)->AddField(3, Gff4::FieldType(0xe));
}
