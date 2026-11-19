// Candidate for 0x0080D010 PlotItems::SaveEmpty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemLocation {
public:
    void SaveEmptyItemList(void* save_struct, unsigned int field_id);
};

class PlotItems {
public:
    void SaveEmpty(void* saveStruct);
};

// FUNCTION: 0x0080D010
void PlotItems::SaveEmpty(void* saveStruct) {
    ((ItemLocation*)this)->SaveEmptyItemList(saveStruct, 0x3f53);
}
