// Candidate for 0x0080D160 Backpack::Load. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ListItemLocation {
public:
    void LoadItemList(void* blockRef, void* arg);
};

class Backpack : public ListItemLocation {
public:
    void Load(void* saveStruct);
};

// FUNCTION: 0x0080D160
void Backpack::Load(void* saveStruct)
{
    LoadItemList(saveStruct, (void*)0x3f52);
}
