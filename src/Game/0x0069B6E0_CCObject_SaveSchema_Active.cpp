// Candidate for 0x0069B6E0 CCObject::SaveSchema_Active. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class TypeWord {
public:
    unsigned int word;
    TypeWord(unsigned int w) : word(w) {}
    TypeWord(const TypeWord& o) : word(o.word) {}
};
class Template {
public:
    void AddField(unsigned int id, TypeWord typeWord);
};
}

class CCObject {
public:
    static void SaveSchema_Active(void* builder, int unused);
};

// FUNCTION: 0x0069B6E0
void CCObject::SaveSchema_Active(void* builder, int unused)
{
    static_cast<Gff4::Template*>(builder)->AddField(0x3f49, Gff4::TypeWord(0));
}
// (end)
