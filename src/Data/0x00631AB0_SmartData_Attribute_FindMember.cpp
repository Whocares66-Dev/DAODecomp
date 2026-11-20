void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
 int unk0; T* first; T* last;
 static T s_default;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 const T& operator[](unsigned int i) const {
  if (i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first+i); }
  return s_default;
 }
};
}
class ObjectIDArrayMemberLookup {};
class CCObject {};
class CClientExoApp { public: CCObject* GetObjectById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
struct Stub { ECBase::ECDynArray<unsigned int>* GetAddress_0xC(); };
namespace SmartData {
class InternalStorage {}; class ObserverNotification {};
extern int g_nullAttribute;
template<class T, class L, class S, class N> class Attribute { public: void* FindMember(unsigned int); };
}
// FUNCTION: 0x00631AB0
template<> void* SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token) {
 ECBase::ECDynArray<unsigned int>* arr = ((Stub*)this)->GetAddress_0xC();
 if (token < arr->size()) {
  CCObject* obj = g_clientExoApp->GetObjectById((*arr)[token]);
  if (obj) return (char*)obj + 0x34;
 }
 return &SmartData::g_nullAttribute;
}
