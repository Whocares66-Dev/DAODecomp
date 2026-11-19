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
class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
int __stdcall DefineSaveprofileProfileStructFields(void* builder, void* file);
}

// FUNCTION: 0x00487670
int __stdcall Gff4::DefineSaveprofileProfileStructFields(void* builder, void* file)
{
    Gff4::Template* t = (Gff4::Template*)builder;
    t->AddField(0x6594, Gff4::FieldType(0xe));
    t->AddField(0x6595, Gff4::FieldType(0x80000000));
    return ((Gff4::RootedFile*)file)->AddTemplate(builder);
}
