// Candidate for 0x0069B720 CCObject::SaveSchema_Immortal. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord() : value(0) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};
class Template {
public:
    void AddField(unsigned int id, TypeWord typeWord);
};
}

class CCObject {
public:
    static void SaveSchema_Immortal(Gff4::Template* builder, int unused);
};

// FUNCTION: 0x0069B720
void CCObject::SaveSchema_Immortal(Gff4::Template* builder, int unused)
{
    builder->AddField(0x3f5c, Gff4::TypeWord());
}
