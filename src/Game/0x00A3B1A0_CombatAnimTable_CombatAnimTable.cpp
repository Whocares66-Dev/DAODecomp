// Candidate for 0x00A3B1A0 CombatAnimTable::~CombatAnimTable.

namespace std {
template <class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

void operator_delete(void* p);

struct Core {
    void ClearMapOfOwnedVectors();
};

struct Map {
    int unk0;
    void* head;
    int size;
    int pad[2];
    struct It { void* c; void* p; };
    It FUN_006804E0(It first, It last);
    It erase(It first, It last) { return FUN_006804E0(first, last); }
    ~Map() {
        It last = { this, head };
        It first = { this, *(void**)head };
        erase(first, last);
        operator_delete(head);
        head = 0;
        size = 0;
    }
};

class CombatAnimTable : public Core {
public:
    Map rowsByKey;                       // +0x00 (0x14 bytes)
    std::vector<void*> firstWidths;      // +0x14
    std::vector<void*> thirdWidths;      // +0x24
    std::vector<void*> secondWidths;     // +0x34
    int thirdBits;                       // +0x44
    int firstBits;                       // +0x48
    int secondBits;                      // +0x4C

    ~CombatAnimTable();
};

// FUNCTION: 0x00A3B1A0
CombatAnimTable::~CombatAnimTable()
{
    ClearMapOfOwnedVectors();
}
