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

class CCTrigger {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

class CCTriggerTrap : public CCTrigger {
public:
    static void DefineSaveStruct(void* templ, void* registry);
};

// FUNCTION: 0x0079B8B0
void CCTriggerTrap::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    Gff4::Template* t = (Gff4::Template*)templ;
    t->AddField(0x3ee7, Gff4::FieldType(0));
    t->AddField(0x3ee8, Gff4::FieldType(0));
    t->AddField(0x3ee9, Gff4::FieldType(5));
    t->AddField(0x3eea, Gff4::FieldType(5));
    t->AddField(0x3eeb, Gff4::FieldType(5));
}
