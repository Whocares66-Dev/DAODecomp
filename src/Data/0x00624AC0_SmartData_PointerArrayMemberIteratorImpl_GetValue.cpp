extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GUI {
class GUIScreenshotInfo {
public:
    char pad0[0x1c];
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first; // +4
    T* last;  // +8
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

namespace SmartData {
template<class T>
class PointerArrayMemberIteratorImpl {
public:
    virtual ~PointerArrayMemberIteratorImpl() {}
    virtual void IncrementDword_0x8();
    virtual int IsValid();
    void* GetValue();
    T* view;   // +4
    int index;                   // +8
};
}

// FUNCTION: 0x00624AC0
void* SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >::GetValue()
{
    unsigned int i = (unsigned int)index;
    ECBase::ECDynArray<GUI::GUIScreenshotInfo*>* a = view;
    GUI::GUIScreenshotInfo** p;
    if (a->first == 0 || i >= a->size())
        p = &ECBase::ECDynArray<GUI::GUIScreenshotInfo*>::s_default;
    else
        p = &a->ElementAt(i);
    GUI::GUIScreenshotInfo* v = *p;
    if (v != 0)
        return (char*)v + 0x1c;
    return 0;
}
