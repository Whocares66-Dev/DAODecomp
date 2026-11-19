namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring() throw();
};
}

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

    std::wstring name;
    int useCount;
    int stateCount;
    Row* rows;

    ~PlaceableStateTable() throw();
};

// FUNCTION: 0x00A3BA20
PlaceableStateTable::~PlaceableStateTable() throw()
{
    int i = 0;
    if (stateCount > 0) {
        do {
            if (rows[i].animations != 0) {
                delete rows[i].animations;
                rows[i].animations = 0;
            }
            ++i;
        } while (i < stateCount);
    }
    if (rows != 0) {
        delete rows;
        rows = 0;
    }
}
