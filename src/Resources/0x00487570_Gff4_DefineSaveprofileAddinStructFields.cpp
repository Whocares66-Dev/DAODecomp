namespace Gff4 {
struct FieldType {
    unsigned int v;
    FieldType(unsigned int x) : v(x) {}
    FieldType(const FieldType& o) : v(o.v) {}
};
struct Template {
    void AddField(unsigned int id, FieldType typeWord);
};
}

// FUNCTION: 0x00487570
void __stdcall DefineSaveprofileAddinStructFields(void* builder, void* file)
{
    Gff4::Template* t = (Gff4::Template*)builder;
    t->AddField(0x65f6, Gff4::FieldType(0xe));
    t->AddField(0x65f9, Gff4::FieldType(0xe));
    t->AddField(0x65fa, Gff4::FieldType(0xe));
    t->AddField(0x65f8, Gff4::FieldType(0));
    t->AddField(0x65f7, Gff4::FieldType(0));
}
