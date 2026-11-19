class PlaceableStateTable {
public:
    class Row {
    public:
        unsigned int* animations;
        unsigned short action0;
        unsigned short result0;
        unsigned short result0Variation;
        unsigned short action1;
        unsigned short result1;
        unsigned short result1Variation;
        int blockVis;
    };

    char pad0[0x20];
    int stateCount;
    Row* rows;

    unsigned int GetBlockVis(int state);
};

// FUNCTION: 0x00A3BAC0
unsigned int PlaceableStateTable::GetBlockVis(int state)
{
    if (state < stateCount && state >= 0) {
        return rows[state].blockVis;
    }
    return 0;
}
