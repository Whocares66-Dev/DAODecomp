namespace SmartData {
class ArrayMemberIteratorImpl {
public:
    char pad0[4];
    struct ArrayData {
        int unk0;
        int first;
        int last;
    }* container;
    int index;
    int IsValid();
};
}

// FUNCTION: 0x006B01A0
int SmartData::ArrayMemberIteratorImpl::IsValid()
{
    if (index >= 0) {
        int first = container->first;
        int count = (first == 0) ? 0 : (container->last - first) >> 4;
        if (index < count)
            return 1;
    }
    return 0;
}
