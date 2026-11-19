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

// FUNCTION: 0x005DFF20
int SmartData::ArrayMemberIteratorImpl::IsValid()
{
    if (index >= 0) {
        int first = container->first;
        int count = (first == 0) ? 0 : (container->last - first) / 0x28;
        if (index < count)
            return 1;
    }
    return 0;
}
