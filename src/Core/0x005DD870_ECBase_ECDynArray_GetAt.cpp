namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class A, class B, class C, class D> struct Attribute { int pad[10]; };
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    void* GetAt(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    int pad0;
    T* first;
    T* last;
    static T s_default;
};
}
// FUNCTION: 0x005DD870
void* ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::GetAt(unsigned int index)
{
    if (index < size()) return &(*this)[index];
    return &s_default;
}
