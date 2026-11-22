#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

namespace SmartData {class Attribute {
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
            PointerArrayMemberIteratorImpl<FilteredGroupedItemView>* iterator = (PointerArrayMemberIteratorImpl<FilteredGroupedItemView>*)p;
            iterator->view = (FilteredGroupedItemView*)v;
            new (p) PointerArrayMemberIteratorImpl<FilteredGroupedItemView>;
            iterator->index = 0;
            return iterator;
        }
    }
    return 0;
}


