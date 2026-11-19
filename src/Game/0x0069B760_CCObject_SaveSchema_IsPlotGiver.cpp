// Candidate for 0x0069B760 CCObject::SaveSchema_IsPlotGiver. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct TypeWord {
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
    static void SaveSchema_IsPlotGiver(Gff4::Template* builder, int unused);
};

// FUNCTION: 0x0069B760
void CCObject::SaveSchema_IsPlotGiver(Gff4::Template* builder, int unused)
{
    builder->AddField(0x4047, Gff4::TypeWord(0));
}
