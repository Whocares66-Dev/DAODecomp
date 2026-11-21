extern "C" void __cdecl _invalid_parameter_noinfo();
class Stub { public: void* GetAddress_0xC(); float GetFloat_0xC(); };
class CCreatureAttribute { public: int pad0[0x58/4]; Stub value; };
namespace ECBase {
template<class T> class ECDynArray { public:
 int unk0; T* begin; T* end; static T s_default;
 unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end-begin); }
 T& vec_at(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
 T& operator[](unsigned int i) { if (i < size()) return vec_at(i); return s_default; }
}; }
class CCCreature { public: int pad0[0x528/4]; Stub attributes; float GetAttributeBase(unsigned int index); };
// FUNCTION: 0x0071A230
float CCCreature::GetAttributeBase(unsigned int index) {
 ECBase::ECDynArray<CCreatureAttribute*>* list = (ECBase::ECDynArray<CCreatureAttribute*>*)attributes.GetAddress_0xC();
 return (*list)[index]->value.GetFloat_0xC();
}

