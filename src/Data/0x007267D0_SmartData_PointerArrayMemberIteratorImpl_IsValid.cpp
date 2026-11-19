class PRCInstalledContent;

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first; // +4
    T* last;  // +8
};
}

namespace SmartData {
template<class T>
class PointerArrayMemberIteratorImpl {
public:
    virtual ~PointerArrayMemberIteratorImpl() {}
    virtual void IncrementDword_0x8();
    virtual int IsValid();
    T* view;   // +4
    int index; // +8
};
}

// FUNCTION: 0x007267D0
int SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent*> >::IsValid()
{
    if (index >= 0) {
        ECBase::ECDynArray<PRCInstalledContent*>* a = view;
        PRCInstalledContent** b = a->first;
        int count;
        if (b == 0)
            count = 0;
        else
            count = (int)(a->last - b);
        if (index < count)
            return 1;
    }
    return 0;
}
