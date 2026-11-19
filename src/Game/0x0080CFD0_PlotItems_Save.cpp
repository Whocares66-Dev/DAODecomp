// Candidate for 0x0080CFD0 PlotItems::Save. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemLocation {
public:
    static void __stdcall SaveItemList(void* structBuilder, unsigned int listId);
};

class PlotItems {
public:
    void Save(void* saveStruct);
};

// FUNCTION: 0x0080CFD0
void PlotItems::Save(void* saveStruct)
{
    ItemLocation::SaveItemList(saveStruct, 0x3f53);
}
