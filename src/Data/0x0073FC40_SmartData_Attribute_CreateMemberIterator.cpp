#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
#include <new>

class PlotItems;



// FUNCTION: 0x0073FC40
template <>
void* SmartData::Attribute<PlotItems*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    PlotItems* v = value;
    if (v != 0)
    {
        PointerArrayMemberIteratorImpl<PlotItems>* result = static_cast<PointerArrayMemberIteratorImpl<PlotItems>*>(::operator new(sizeof(PointerArrayMemberIteratorImpl<PlotItems>)));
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
