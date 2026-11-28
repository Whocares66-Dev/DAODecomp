namespace ECMemory
{
void __cdecl Free(void *p);
}

namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};

template <class T> struct list
{
    int unk0;
    void *head;
    int pad[2];
    void clear();
};

template <class A, class B> struct pair
{
    int pad[0x10];
    ~pair();
};
} // namespace std

struct SynchPairStandIn
{
    int pad[0x10];
    ~SynchPairStandIn();
};

struct HashMapStandIn
{
    int pad0;
    std::list<int> nodes; // +0x04
    void *bFirst;         // +0x14
    void *bLast;          // +0x18
    void *bEnd;           // +0x1c
    ~HashMapStandIn()
    {
        if (bFirst != 0)
        {
            ECMemory::Free(bFirst);
        }
        bFirst = 0;
        bLast = 0;
        bEnd = 0;
        std::list<int> *l = &nodes;
        l->clear();
        ECMemory::Free(l->head);
        l->head = 0;
    }
};

struct StringMap
{
    HashMapStandIn map;            // +0x00
    int pad2[2];                   // +0x20
    std::wstring name;             // +0x28
    std::pair<int, int> footprint; // +0x44
    ~StringMap();
};

// FUNCTION: 0x0056E9D0
StringMap::~StringMap()
{
}
