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

class CAIEvent {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

// FUNCTION: 0x0079C140
void CAIEvent::DefineSaveStruct(void* templ, void* registry)
{
    Gff4::Template* t = (Gff4::Template*)templ;
    t->AddField(0x40f7, Gff4::FieldType(4));
    t->AddField(0x40f8, Gff4::FieldType(4));
    t->AddField(0x40f9, Gff4::FieldType(4));
    t->AddField(0x40fa, Gff4::FieldType(4));
    t->AddField(0x40fb, Gff4::FieldType(4));
}
