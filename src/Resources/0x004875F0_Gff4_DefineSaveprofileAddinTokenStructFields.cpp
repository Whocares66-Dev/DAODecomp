namespace Gff4 {
struct FieldTypeWord {
    unsigned int value;
    FieldTypeWord(unsigned int v) : value(v) {}
    FieldTypeWord(const FieldTypeWord& o) : value(o.value) {}
};

class Template {
public:
    void AddField(unsigned int id, FieldTypeWord typeWord);
};

// FUNCTION: 0x004875F0
void __stdcall DefineSaveprofileAddinTokenStructFields(Template* builder, void* file)
{
    FieldTypeWord a(0xe);
    builder->AddField(0x65f6, a);
    FieldTypeWord b(0xe);
    builder->AddField(0x65f9, b);
}
}
