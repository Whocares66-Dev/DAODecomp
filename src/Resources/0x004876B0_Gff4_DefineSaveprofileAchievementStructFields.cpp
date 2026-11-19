struct Gff4 {
    struct FieldType {
        unsigned int raw;
        FieldType(unsigned int r) : raw(r) {}
        FieldType(const FieldType& o) : raw(o.raw) {}
    };
    struct Template {
        void AddField(unsigned int id, FieldType type);
    };
    static void __stdcall DefineSaveprofileAchievementStructFields(void* builder, void* file);
};

// FUNCTION: 0x004876B0
void __stdcall Gff4::DefineSaveprofileAchievementStructFields(void* builder, void* file)
{
    Gff4::Template* t = (Gff4::Template*)builder;
    t->AddField(0x6597, Gff4::FieldType(4));
    t->AddField(0x6598, Gff4::FieldType(4));
    t->AddField(0x6599, Gff4::FieldType(4));
    t->AddField(0x659a, Gff4::FieldType(4));
    t->AddField(0x659b, Gff4::FieldType(0xe));
}
