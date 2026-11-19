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

class CreaturePropertySimple {
public:
    static void DefineSaveStruct(Gff4::Template* templ, void* registry);
};

class CreaturePropertyAttribute {
public:
    static void DefineSaveStruct(Gff4::Template* templ, void* registry);
};

// FUNCTION: 0x0079D2D0
void CreaturePropertyAttribute::DefineSaveStruct(Gff4::Template* templ, void* registry)
{
    CreaturePropertySimple::DefineSaveStruct(templ, registry);
    templ->AddField(0x3fad, Gff4::FieldType(8));
}
