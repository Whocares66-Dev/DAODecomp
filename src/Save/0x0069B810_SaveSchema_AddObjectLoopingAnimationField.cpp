// Candidate for 0x0069B810 SaveSchema::AddObjectLoopingAnimationField. Check: python tools/daocheck.py <this file>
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

class SaveSchema {
public:
    static void AddObjectLoopingAnimationField(void* builder);
};

// FUNCTION: 0x0069B810
void SaveSchema::AddObjectLoopingAnimationField(void* builder)
{
    ((Gff4::Template*)builder)->AddField(0x3f80, Gff4::FieldType(4));
}
