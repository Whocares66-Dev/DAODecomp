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

class HostilityRow {
public:
    static void DefineSaveStruct(void* schema);
};

// FUNCTION: 0x0064BDA0
void HostilityRow::DefineSaveStruct(void* schema)
{
    ((Gff4::Template*)schema)->AddField(0x4043, Gff4::FieldType(4));
    ((Gff4::Template*)schema)->AddField(0x4044, Gff4::FieldType(0x80000004));
}
