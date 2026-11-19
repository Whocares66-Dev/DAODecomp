void* __cdecl operator_new(unsigned int size);

class FilteredGroupedItemView;

namespace SmartData {
template <class T>
class PointerArrayMemberIteratorImpl {
public:
    virtual ~PointerArrayMemberIteratorImpl() {}
    int unk04;
    int unk08;
    PointerArrayMemberIteratorImpl(int v) : unk04(v), unk08(0) {}
};

class Attribute {
public:
    char pad0[0xc];
    int value0C;
    void* CreateMemberIterator();
};
}

inline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00729B10
void* SmartData::Attribute::CreateMemberIterator()
{
    int v = value0C;
    if (v != 0)
    {
        void* p = operator_new(12);
        if (p != 0)
        {
            return new (p) PointerArrayMemberIteratorImpl<FilteredGroupedItemView>(v);
        }
    }
    return 0;
}
