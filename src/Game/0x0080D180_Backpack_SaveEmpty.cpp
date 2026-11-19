// Candidate for 0x0080D180 Backpack::SaveEmpty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemLocation {
public:
    void SaveEmptyItemList(void* save_struct, unsigned int field_id);
};

class Backpack : public ItemLocation {
public:
    void SaveEmpty(void* saveStruct);
};

// FUNCTION: 0x0080D180
void Backpack::SaveEmpty(void* saveStruct)
{
    ItemLocation::SaveEmptyItemList(saveStruct, 0x3f52);
}
