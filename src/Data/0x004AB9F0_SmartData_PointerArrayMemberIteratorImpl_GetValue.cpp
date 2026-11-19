class PRCInstalledContent;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first; // +4
    T* last;  // +8
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    static T s_default;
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
    void* GetValue();
};
}

// FUNCTION: 0x004AB9F0
void* SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent*> >::GetValue()
{
    PRCInstalledContent* obj = *(PRCInstalledContent**)view->At(index);
    if (obj != 0)
        return (char*)obj + 0x1c;
    return 0;
}
