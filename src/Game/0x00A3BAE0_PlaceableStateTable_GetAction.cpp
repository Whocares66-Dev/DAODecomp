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

    unsigned short GetAction(int state, int index);
};

// FUNCTION: 0x00A3BAE0
unsigned short PlaceableStateTable::GetAction(int state, int index)
{
    unsigned short result = 0;
    if (state >= 0 && state < stateCount && index >= 0 && index < 2) {
        result = (&rows[state].action0)[index * 3];
    }
    return result;
}
