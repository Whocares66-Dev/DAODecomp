struct FieldType {
    unsigned int v;
    FieldType(unsigned int x) : v(x) {}
    FieldType(const FieldType& o) : v(o.v) {}
};

namespace Gff4 {
class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
};
}

class ItemLocation {
public:
    static void __cdecl AddItemListToSchema(void* schema_builder, unsigned int field_id, unsigned int unused);
};

class ListItemLocation {
public:
    static void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused);
};

// FUNCTION: 0x007CAC90
void __cdecl ListItemLocation::AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused)
{
    ItemLocation::AddItemListToSchema(tmpl, listLabel, unused);
    reinterpret_cast<Gff4::Template*>(tmpl)->AddField(0x3f62, FieldType(5));
}
