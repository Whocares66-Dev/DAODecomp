// Candidate for 0x00A0E250 FUN_00A0E250. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct FXTable {
    char pad[0x18];
    char *rows;
};

class FXHolder {
public:
    char pad[0x28];
    FXTable *table;
    unsigned int GetRowValue(int index);
};

// FUNCTION: 0x00A0E250
unsigned int FXHolder::GetRowValue(int index)
{
    return *(unsigned int *)(table->rows + (index << 4) + 0xc);
}
