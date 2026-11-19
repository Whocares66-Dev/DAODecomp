// Candidate for 0x007CA4B0 Money::SaveSchema. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord(unsigned int v) : value(v) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};
struct Template {
    void AddField(unsigned int id, TypeWord typeWord);
};
}

class Money {
public:
    static void SaveSchema(void* saveTemplate);
};

// FUNCTION: 0x007CA4B0
void Money::SaveSchema(void* saveTemplate)
{
    Gff4::Template* t = static_cast<Gff4::Template*>(saveTemplate);
    t->AddField(0x3f54, 5);
}
