// Candidate for 0x0080CFF0 PlotItems::Load. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemLocation {
public:
    void LoadItemList(void* structReader, unsigned int listId);
};

class PlotItems : public ItemLocation {
public:
    void Load(void* saveStruct);
};

// FUNCTION: 0x0080CFF0
void PlotItems::Load(void* saveStruct)
{
    LoadItemList(saveStruct, 0x3f53);
}
