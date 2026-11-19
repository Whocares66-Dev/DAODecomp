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

    char pad0[0x1c];
    int useCount;
    int stateCount;
    Row* rows;

    unsigned short GetActionResult(int state, unsigned int action, unsigned int variation);
};

// FUNCTION: 0x00A3BB10
unsigned short PlaceableStateTable::GetActionResult(int state, unsigned int action, unsigned int variation)
{
    unsigned short result = 0xffff;
    if (state >= 0 && state < stateCount && action != 0) {
        Row* row = &rows[state];
        int i = 0;
        unsigned short* p = &row->action0;
        for (; i < 2; ++i) {
            if (*p == action) {
                if ((unsigned char)variation == 0) {
                    result = (&row->result0)[i * 3];
                } else {
                    result = (&row->result0Variation)[i * 3];
                }
                break;
            }
            p += 3;
        }
    }
    return result;
}
