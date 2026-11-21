extern "C" void __cdecl _invalid_parameter_noinfo();
class CGameEffect { public: int pad0[8]; unsigned int effectId; };
namespace std {
template<class T> class vector { public:
 int unk0; T* first; T* last; T* capacity;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> { public:
 static T s_default;
 T& operator[](unsigned int i) { if (i < this->size()) return std::vector<T>::operator[](i); return s_default; }
};
}
class CCCombatData { public: int pad0[0x68/4]; ECBase::ECDynArray<CGameEffect*> impactEffects; CGameEffect* FindImpactEffect(unsigned int id); };
// FUNCTION: 0x007C36E0
CGameEffect* CCCombatData::FindImpactEffect(unsigned int id) {
 CGameEffect* result = 0;
 for (unsigned int i=0; i<impactEffects.size(); ++i) {
  if (impactEffects[i]->effectId == id) { result = impactEffects[i]; break; }
 }
 return result;
}
