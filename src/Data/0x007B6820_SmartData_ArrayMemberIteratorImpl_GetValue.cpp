extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute { public: int unk[4]; };
}
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last;
 static T s_default;
 __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
 __forceinline T& ElementAt(unsigned n) {
   if (!(n < size())) _invalid_parameter_noinfo();
   return first[n];
 }
 __forceinline T* GetOrDefault(unsigned n) {
   if (first != 0) {
     if (n < size()) return &ElementAt(n);
   }
   return &s_default;
 }

};
}
namespace SmartData {
template<class T> class ArrayMemberIteratorImpl {
public:
 char pad0[4]; T* container; unsigned index;
 void* GetValue();
};
typedef Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> FloatAttribute;
typedef ECBase::ECDynArray<FloatAttribute> FloatArray;
}
// FUNCTION: 0x007B6820
void* SmartData::ArrayMemberIteratorImpl<SmartData::FloatArray>::GetValue()
{
 return container->GetOrDefault(index);
}

