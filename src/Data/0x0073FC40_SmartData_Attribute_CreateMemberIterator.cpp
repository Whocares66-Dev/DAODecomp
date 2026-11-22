#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
#include <new>

class PlotItems;

void* __cdecl operator_new(unsigned int size);

namespace SmartData {

class Attribute {
public:
    int pad0[3];
    PlotItems* value0C;
    void* CreateMemberIterator();
};

}

// FUNCTION: 0x0073FC40
void* SmartData::Attribute::CreateMemberIterator()
{
    PlotItems* v = value0C;
    if (v != 0)
    {
        PointerArrayMemberIteratorImpl<PlotItems>* result = static_cast<PointerArrayMemberIteratorImpl<PlotItems>*>(operator_new(sizeof(PointerArrayMemberIteratorImpl<PlotItems>)));
        if (result != 0)
        {
            result->view = v;
            new (result) PointerArrayMemberIteratorImpl<PlotItems>;
            result->index = 0;
            return result;
        }
    }
    return 0;
}
