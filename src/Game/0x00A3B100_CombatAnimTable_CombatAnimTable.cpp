// Candidate for 0x00A3B100 CombatAnimTable::CombatAnimTable.

namespace std {
struct _Tree {
    void* _Buynode();
};
template <class T>
struct vector {
    int pad[4];
    vector(int alloc);
    ~vector();
};
}

struct CombatRowMap {
    int pad0;
    int head;               // +0x04
    int size;               // +0x08
    int pad1;               // +0x0C
    int defaultValue;       // +0x10
    ~CombatRowMap();
    __forceinline CombatRowMap() {
        head = (int)((std::_Tree*)this)->_Buynode();
        *(unsigned char*)(head + 0x15) = 1;
        ((int*)head)[1] = head;
        ((int*)head)[0] = head;
        ((int*)head)[2] = head;
        size = 0;
        defaultValue = 0;
    }
};

class CombatAnimTable {
public:
    CombatRowMap rowsByKey;                  // +0x00 (0x14 bytes)
    std::vector<unsigned int> firstWidths;   // +0x14
    std::vector<unsigned int> thirdWidths;   // +0x24
    std::vector<unsigned int> secondWidths;  // +0x34
    int thirdBits;          // +0x44
    int firstBits;          // +0x48
    int secondBits;         // +0x4C

    CombatAnimTable();
};

// FUNCTION: 0x00A3B100
CombatAnimTable::CombatAnimTable() : firstWidths(0), thirdWidths(0), secondWidths(0)
{
}
