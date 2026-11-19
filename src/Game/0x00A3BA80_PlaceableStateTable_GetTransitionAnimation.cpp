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

    unsigned int GetTransitionAnimation(unsigned short fromState, unsigned short toState);
};

// FUNCTION: 0x00A3BA80
unsigned int PlaceableStateTable::GetTransitionAnimation(unsigned short fromState, unsigned short toState)
{
    if (toState == 0xffff) {
        toState = fromState;
    }
    if ((int)(unsigned int)fromState < stateCount && (int)(unsigned int)toState < stateCount) {
        return rows[fromState].animations[toState];
    }
    return 0;
}
