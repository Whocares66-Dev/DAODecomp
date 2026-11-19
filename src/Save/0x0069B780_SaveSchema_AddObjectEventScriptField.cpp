// Candidate for 0x0069B780 SaveSchema::AddObjectEventScriptField. Check: python tools/daocheck.py <this file>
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
    static void AddObjectEventScriptField(void* builder);
};

// FUNCTION: 0x0069B780
void SaveSchema::AddObjectEventScriptField(void* builder)
{
    ((Gff4::Template*)builder)->AddField(0x3f5d, Gff4::FieldType(0xe));
}
