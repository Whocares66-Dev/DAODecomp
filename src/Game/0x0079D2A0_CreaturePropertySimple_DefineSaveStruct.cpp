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
    static void DefineSaveStruct(Gff4::Template* templ, void* registry);
};

class CreaturePropertySimple {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

// FUNCTION: 0x0079D2A0
void CreaturePropertySimple::DefineSaveStruct(void* templ, void* registry)
{
    CreatureProperty::DefineSaveStruct((Gff4::Template*)templ, registry);
    reinterpret_cast<Gff4::Template*>(templ)->AddField(0x3fac, Gff4::FieldType(8));
}
