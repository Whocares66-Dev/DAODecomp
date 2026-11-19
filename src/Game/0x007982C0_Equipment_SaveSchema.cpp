namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord(unsigned int v) : value(v) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};
struct Template {
    void AddField(unsigned int id, TypeWord typeWord);
};
}

struct ItemLocation {
    static void AddItemListToSchema(void* schema_builder, int itemListField, unsigned int fieldId);
};

class Equipment {
public:
    static void SaveSchema(void* builder, int itemListField);
};

// FUNCTION: 0x007982C0
void Equipment::SaveSchema(void* builder, int itemListField)
{
    Gff4::Template* t = static_cast<Gff4::Template*>(builder);
    t->AddField(0x3f5a, 4);
    ItemLocation::AddItemListToSchema(builder, itemListField, 0x3f5b);
}
