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

// keeps its own CCPlaceable: C2065 'field_0x2C4' : undeclared identifier
class CCPlaceable {
public:
    char pad0[0x2C4];
    unsigned char field_0x2C4;
    char pad1[0x654 - 0x2C5];
    PlaceableStateTable* stateTable;
    unsigned short state;
    short GetAction(unsigned int param_1);
};

// FUNCTION: 0x0074C720
short CCPlaceable::GetAction(unsigned int param_1)
{
    unsigned short result = 0;
    if (stateTable != 0) {
        result = stateTable->GetAction(state, param_1);
        if (result == 4 && field_0x2C4 != 0)
            return 0;
    }
    return result;
}
