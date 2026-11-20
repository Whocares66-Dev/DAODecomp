// Candidate for 0x00433A80 FUN_00433A80. Check: python tools/daocheck.py <this file>

struct FeslIndexTable {
    int* items;
};

struct FeslIndexOwner {
    int pad0;
    FeslIndexTable* table;

    int GetItem(int index);
};

// FUNCTION: 0x00433A80
int FeslIndexOwner::GetItem(int index)
{
    return table->items[index];
}
