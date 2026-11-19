// Candidate for 0x0069B740 CCObject::SaveSchema_Plot. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct FieldType {
    unsigned int word;
    FieldType() : word(0) {}
    FieldType(const FieldType& o) : word(o.word) {}
};
class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
};
}

class CCObject {
public:
    static void SaveSchema_Plot(void* builder, int unused);
};

// FUNCTION: 0x0069B740
void CCObject::SaveSchema_Plot(void* builder, int unused)
{
    static_cast<Gff4::Template*>(builder)->AddField(0x3f7a, Gff4::FieldType());
}
