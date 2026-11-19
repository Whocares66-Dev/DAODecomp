// Candidate for 0x0069B7F0 SaveSchema::AddObjectNameField. Check: python tools/daocheck.py <this file>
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

class SaveSchema {
public:
    static void AddObjectNameField(void* builder);
};

// FUNCTION: 0x0069B7F0
void SaveSchema::AddObjectNameField(void* builder)
{
    ((Gff4::Template*)builder)->AddField(0x3f7f, Gff4::TypeWord(0x11));
}
