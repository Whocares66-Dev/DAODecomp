// Candidate for 0x0069B700 CCObject::SaveSchema_InteractionRadius. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class FieldId {
public:
    FieldId(int v) : value(v) {}
    FieldId(const FieldId& o) : value(o.value) {}
    int value;
};
class Template {
public:
    void AddField(unsigned int id, FieldId typeWord);
};
}

class CCObject {
public:
    static void SaveSchema_InteractionRadius(void* builder, int unused);
};

// FUNCTION: 0x0069B700
void CCObject::SaveSchema_InteractionRadius(void* builder, int unused)
{
    Gff4::Template* t = (Gff4::Template*)builder;
    t->AddField(0x3f86, Gff4::FieldId(8));
}
