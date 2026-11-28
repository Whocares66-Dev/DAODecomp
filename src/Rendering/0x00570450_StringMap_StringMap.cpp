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

template <class T> struct vector;
} // namespace std

namespace Math
{
struct Vector4f;
}

struct IMemoryFootprint
{
    virtual ~IMemoryFootprint()
    {
    }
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

template <class T> struct StringMapTail
{
    typedef IMemoryFootprint type;
};

template <class T> struct StringMap
{
    HashMapStandIn map;                   // +0x00
    int pad2[2];                          // +0x20
    std::wstring name;                    // +0x28
    typename StringMapTail<T>::type tail; // +0x44
    ~StringMap();
};

typedef StringMap<std::vector<Math::Vector4f> > InnerStringMap;

template <> struct StringMapTail<InnerStringMap>
{
    typedef InnerStringMap type;
};

// FUNCTION: 0x00570450
template <> StringMap<InnerStringMap>::~StringMap()
{
}
