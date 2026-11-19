// Candidate for 0x0080D120 Backpack::SaveSchema. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ListItemLocation {
public:
    static void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused);
};

class Backpack {
public:
    static void __cdecl SaveSchema(void* schema, void* arg2);
};

// FUNCTION: 0x0080D120
void __cdecl Backpack::SaveSchema(void* schema, void* arg2)
{
    ListItemLocation::AddSaveFieldsToSchema(schema, (unsigned int)arg2, 0x3f52);
}
