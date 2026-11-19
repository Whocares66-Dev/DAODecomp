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

class CreaturePropertyAttribute {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

class CreaturePropertyDepletable {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

// FUNCTION: 0x0079D300
void CreaturePropertyDepletable::DefineSaveStruct(void* templ, void* registry)
{
    CreaturePropertyAttribute::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3fae, Gff4::FieldType(8));
    ((Gff4::Template*)templ)->AddField(0x3faf, Gff4::FieldType(5));
    ((Gff4::Template*)templ)->AddField(0x3fb0, Gff4::FieldType(5));
}
