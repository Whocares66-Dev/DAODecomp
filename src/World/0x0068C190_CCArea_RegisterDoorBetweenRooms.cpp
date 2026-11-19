namespace std {
template<class K, class V>
struct map {
    V& operator[](const K& key);
};
template<class T>
struct vector {
    void push_back(const T& value);
};
}

class CCArea {
public:
    char pad0[0x608];
    unsigned char roomsSeenDirty;
    char pad1[0x634 - 0x609];
    std::map<unsigned long long, std::vector<unsigned int> > doorRoomMap;
    void RegisterDoorBetweenRooms(unsigned int doorId, unsigned int roomA, unsigned int roomB);
};

// FUNCTION: 0x0068C190
void CCArea::RegisterDoorBetweenRooms(unsigned int doorId, unsigned int roomA, unsigned int roomB)
{
    unsigned long long key;
    unsigned int lo;
    unsigned int hi;
    if (roomA <= roomB) {
        lo = roomA;
        hi = roomB;
    } else {
        lo = roomB;
        hi = roomA;
    }
    unsigned int* p = (unsigned int*)&key;
    p[0] = lo;
    p[1] = hi;
    std::vector<unsigned int>& v = doorRoomMap[key];
    v.push_back(doorId);
    roomsSeenDirty = 1;
}
