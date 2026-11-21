extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0; T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() { if (!first) return 0; return (unsigned)(last-first); }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (first && i < size()) return at(i); return s_default; }
};
}
namespace SmartData {
template<class A, class B, class C, class D> class Attribute {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 int pad[3];
};
class NamedMemberLookup; class InternalStorage; class ObserverNotification; class IAttribute;
}
namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace Eclipse {
class GroupedInputMappings {
public:
 class GroupedInputs { public: void SetKey(unsigned int*, int); };
 void ClearKeys();
 char pad0[0x58];
 SmartData::Attribute<ECBase::ECHashMap<unsigned, SmartData::IAttribute*, ECBase::ECHashParams<unsigned> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrMap;
 char pad1[0x70];
 std::vector<GroupedInputs*> actions;
};
}
// FUNCTION: 0x00893D70
void Eclipse::GroupedInputMappings::ClearKeys() {

 unsigned i = 0;
 while (i < actions.size()) {
   unsigned int key;
   key = 0;
   actions[i]->SetKey(&key, 0);
   key = 0;
   actions[i]->SetKey(&key, 1);
   ++i;
 }
 return attrMap.v9();
}







