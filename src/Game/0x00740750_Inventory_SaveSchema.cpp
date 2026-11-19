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

class Backpack {
public:
    static void __cdecl SaveSchema(void* schema, void* arg2);
};

class Money {
public:
    static void __cdecl SaveSchema(void* schema, void* arg2);
};

class Inventory {
public:
    static void __cdecl DeclarePlotItemsField(void* a, void* b);
    static void __cdecl SaveSchema(Gff4::Template* schema, void* arg2);
};

// FUNCTION: 0x00740750
void __cdecl Inventory::SaveSchema(Gff4::Template* schema, void* arg2)
{
    Backpack::SaveSchema(schema, arg2);
    DeclarePlotItemsField(schema, arg2);
    Money::SaveSchema(schema, arg2);
    schema->AddField(0x3f63, 0x80000005);
}
