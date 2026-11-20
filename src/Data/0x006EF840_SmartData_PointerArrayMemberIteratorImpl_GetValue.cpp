class AbilityGUIInfo;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first; // +4
    T* last;  // +8
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* GetOrDefault(unsigned int index) {
        if (first != 0) {
            if (index < size()) {
                return &ElementAt(index);
            }
        }
        return &s_default;
    }
};
}

namespace SmartData {
template<class T>
class PointerArrayMemberIteratorImpl {
public:
    virtual ~PointerArrayMemberIteratorImpl() {}
    virtual void IncrementDword_0x8();
    T* view;   // +4
    int index; // +8
    void* GetValue();
};
}

// FUNCTION: 0x006EF840
void* SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo*> >::GetValue()
{
    AbilityGUIInfo** p = view->GetOrDefault(index);
    if (*p != 0)
        return (void*)((char*)*p + 0x1c);
    return (void*)0;
}
