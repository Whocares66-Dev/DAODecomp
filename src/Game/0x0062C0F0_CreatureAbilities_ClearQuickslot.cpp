class AbilityInstance;
namespace SmartData {
struct PointerMemberLookup {}; struct IndexedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
 virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void Set(T);
 int pad[3];
};
}
typedef SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AbilityAttribute;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int unk0; T* first; T* last;
 __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
 __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 __forceinline T& operator[](unsigned i) { if (i < size()) return std::vector<T>::operator[](i); return s_default; }
};
}
struct Stub { void* GetAddress_0xC(); };
class QuickslotEntry;
namespace std { template<class K, class V> class map { public: int pad[5]; void FUN_0062BC20(unsigned int*); }; }
class CreatureAbilities {
public:
 int pad0[4];
 SmartData::Attribute<ECBase::ECDynArray<AbilityAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> quickSlots;
 int pad1[(0x14c - 0x20)/4];
 std::map<int, QuickslotEntry*> quickbars[5];
 int activeQuickbar;
 void ClearQuickslot(unsigned int slot);
};
// FUNCTION: 0x0062C0F0
void CreatureAbilities::ClearQuickslot(unsigned int slot) {

 unsigned int idx = slot;
 if (idx > 0x31) return;
 std::map<int, QuickslotEntry*>* bucket = &quickbars[activeQuickbar];
 ECBase::ECDynArray<AbilityAttribute>* av = (ECBase::ECDynArray<AbilityAttribute>*)((Stub*)&quickSlots)->GetAddress_0xC();
 (*av)[idx].Set(0);
 bucket->FUN_0062BC20(&slot);
}



