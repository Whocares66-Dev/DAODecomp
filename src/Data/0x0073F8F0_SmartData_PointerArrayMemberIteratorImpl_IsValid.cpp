class ItemLocation {
public:
    int GetItemCount();
};

class Equipment;

namespace SmartData {
template<class T>
class PointerArrayMemberIteratorImpl {
public:
    virtual ~PointerArrayMemberIteratorImpl() {}
    ItemLocation* location;  // +4
    int index;               // +8
    int IsValid();
};
}

// FUNCTION: 0x0073F8F0
template<class T>
int SmartData::PointerArrayMemberIteratorImpl<T>::IsValid()
{
    if (index >= 0) {
        if (index < location->GetItemCount())
            return 1;
    }
    return 0;
}

template int SmartData::PointerArrayMemberIteratorImpl<Equipment>::IsValid();
