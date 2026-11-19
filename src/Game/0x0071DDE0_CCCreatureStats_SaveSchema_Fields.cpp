namespace Gff4 {
    class FieldType {
    public:
        unsigned int word;
        FieldType(unsigned int w) : word(w) {}
        FieldType(const FieldType& o) : word(o.word) {}
    };
    class Template {
    public:
        void AddField(unsigned int id, FieldType type);
    };
}

namespace CreatureProperties {
    void __cdecl RegisterSaveStructs(void* registry, unsigned char flag);
}

class CCCreatureStats {
public:
    static void SaveSchema_Fields(void* builder, unsigned char flag);
};

// FUNCTION: 0x0071DDE0
void __cdecl CCCreatureStats::SaveSchema_Fields(void* builder, unsigned char flag) {
    CreatureProperties::RegisterSaveStructs(builder, flag);
    Gff4::Template* t = (Gff4::Template*)builder;
    t->AddField(0x3fb1, Gff4::FieldType(0x80000004));
    t->AddField(0x3fb2, Gff4::FieldType(0x80000004));
    t->AddField(0x3fb3, Gff4::FieldType(0x80000004));
    t->AddField(0x4054, Gff4::FieldType(0x80000005));
}
