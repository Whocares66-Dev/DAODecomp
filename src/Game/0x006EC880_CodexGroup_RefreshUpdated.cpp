extern "C" void __cdecl _invalid_parameter_noinfo();
struct Stub { void* GetAddress_0xC(); bool GetByte_0xC(); };
namespace std { template<class T> struct vector { int unk0; T* first; T* last; unsigned int size(); }; }
namespace ECBase {
template<class T> struct ECDynArray {
 int unk0; T* first; T* last;
 __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 __forceinline T& operator[](unsigned int n) { if (!(n < Count())) _invalid_parameter_noinfo(); return *(first+n); }
 __forceinline T& Elem(unsigned int i) { if (i < Count()) return (*this)[i]; return s_default; }
 static T s_default;
}; }
namespace SmartData { class IAttribute { public: virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void NotifyObservers(); }; }
class CodexEntry { public: int pad0[0xd4/4]; Stub updated; };
class CodexGroup { public: int pad0[0x8c/4]; SmartData::IAttribute updated; int pad90[3]; Stub codexList; void RefreshUpdated(); };
// FUNCTION: 0x006EC880
void CodexGroup::RefreshUpdated() {
 bool any = false;
 ECBase::ECDynArray<CodexEntry*>* list = (ECBase::ECDynArray<CodexEntry*>*)codexList.GetAddress_0xC();
 unsigned int i = 0;
 if (((std::vector<unsigned int>*)list)->size() > 0) {
  do { if (list->Elem(i)->updated.GetByte_0xC()) any = true; ++i; } while (i < ((std::vector<unsigned int>*)list)->size());
 }
 *(bool*)((Stub*)&updated)->GetAddress_0xC() = any;
 updated.NotifyObservers();
}
