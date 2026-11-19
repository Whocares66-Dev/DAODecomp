namespace SmartData {
class PointerArrayMemberIteratorImpl;
}

class ItemLocation {
public:
    void* GetItemAttributeByIndex(int index);
};

namespace SmartData {
class PointerArrayMemberIteratorImpl {
public:
    int unk0;
    ItemLocation* location;  // +4
    int index;               // +8
    void* GetValue();
};
}

// FUNCTION: 0x006A4750
void* SmartData::PointerArrayMemberIteratorImpl::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
