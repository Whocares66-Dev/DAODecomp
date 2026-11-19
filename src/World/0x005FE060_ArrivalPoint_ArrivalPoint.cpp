namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
}

class ArrivalPoint {
public:
    int areaResRef[0x44 / 4];
    std::wstring areaTag;
    std::wstring waypointTag;
    int flags7C;
    int pad80[4];
    int pad90[4];
    ~ArrivalPoint();
};

// FUNCTION: 0x005FE060
ArrivalPoint::~ArrivalPoint() {}
