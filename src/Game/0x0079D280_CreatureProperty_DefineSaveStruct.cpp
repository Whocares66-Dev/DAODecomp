// Candidate for 0x0079D280 CreatureProperty::DefineSaveStruct. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};

class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
};
}

class CreatureProperty {
public:
    static void DefineSaveStruct(Gff4::Template* templ);
};

// FUNCTION: 0x0079D280
void CreatureProperty::DefineSaveStruct(Gff4::Template* templ)
{
    templ->AddField(0x3fe1, Gff4::FieldType(2));
}
