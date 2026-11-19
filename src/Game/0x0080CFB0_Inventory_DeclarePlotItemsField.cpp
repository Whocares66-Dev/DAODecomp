// Candidate for 0x0080CFB0 Inventory::DeclarePlotItemsField. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemLocation {
public:
    static void __cdecl AddItemListToSchema(void* schema_builder, void* b, int field_id);
};

class Inventory {
public:
    static void __cdecl DeclarePlotItemsField(void* a, void* b);
};

// FUNCTION: 0x0080CFB0
void __cdecl Inventory::DeclarePlotItemsField(void* a, void* b) {
    ItemLocation::AddItemListToSchema(a, b, 0x3f53);
}
