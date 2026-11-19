namespace PlaceableStateTable {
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

    Row();
};
}

// FUNCTION: 0x00A3B9F0
PlaceableStateTable::Row::Row()
{
    animations = 0;
    blockVis = 0;
    unsigned short* q = &result0;
    int n = 2;
    do {
        q[-1] = 0;
        q[0] = 0xffff;
        q[1] = 0xffff;
        q += 3;
    } while (--n != 0);
}
