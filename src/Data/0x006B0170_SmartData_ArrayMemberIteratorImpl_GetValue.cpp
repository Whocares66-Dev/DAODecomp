namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute { int pad[4]; };
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk00; T* begin; T* end; static T s_default;
 unsigned Size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
 T& operator[](unsigned i) { if (!(i < Size())) _invalid_parameter_noinfo(); return begin[i]; }
 T* At(unsigned i) { if(i < Size()) return &(*this)[i]; return &s_default; }
};
}
namespace SmartData {
template<class T> class ArrayMemberIteratorImpl {
public:
 int unk00; T* container; unsigned index; void* GetValue();
};
}
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
typedef ECBase::ECDynArray<Attr> Arr;
// FUNCTION: 0x006B0170
template<> void* SmartData::ArrayMemberIteratorImpl<Arr>::GetValue() { return container->At(index); }

