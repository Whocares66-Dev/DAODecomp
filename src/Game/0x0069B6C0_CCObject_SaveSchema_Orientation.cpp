// Candidate for 0x0069B6C0 CCObject::SaveSchema_Orientation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class TypeWord {
public:
    unsigned int value;
    TypeWord(unsigned int v) : value(v) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};

class Template {
public:
    void AddField(unsigned int id, TypeWord typeWord);
};
}

class CCObject {
public:
    static void SaveSchema_Orientation(Gff4::Template* builder, int unused);
};

// FUNCTION: 0x0069B6C0
void CCObject::SaveSchema_Orientation(Gff4::Template* builder, int unused)
{
    builder->AddField(5, Gff4::TypeWord(0xd));
}
