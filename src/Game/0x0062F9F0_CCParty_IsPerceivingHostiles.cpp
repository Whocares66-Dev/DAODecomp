extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int pad0; T* _Myfirst; T* _Mylast; T* _Myend;
 unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
 T& operator[](unsigned int n) {
  if (!(n < size())) _invalid_parameter_noinfo();
  return *(_Myfirst + n);
 }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 T& operator[](unsigned int i) {
  if (i < this->size()) return std::vector<T>::operator[](i);
  return s_default;
 }
};
}
class CCCreature { public: bool IsPerceivingHostiles(); };
class CClientExoApp { public: CCCreature* GetCreatureById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
class CCParty { public: int pad0[0x234/4]; ECBase::ECDynArray<unsigned> activePartyIds; bool IsPerceivingHostiles(); };
// FUNCTION: 0x0062F9F0
bool CCParty::IsPerceivingHostiles() {
 bool found = false;
 for (unsigned i = 0; i < activePartyIds.size(); ++i) {
  CCCreature* creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
  if (creature && creature->IsPerceivingHostiles()) { found = true; break; }
 }
 return found;
}
