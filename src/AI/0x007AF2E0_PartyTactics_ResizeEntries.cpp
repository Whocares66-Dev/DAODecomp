#include <vector>
class PartyTacticEntry {
public:
 PartyTacticEntry();
 virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
 virtual ~PartyTacticEntry();
 int pad0[(0x160-4)/4];
};
template<> void std::vector<PartyTacticEntry*>::resize(unsigned);
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 __forceinline T& operator[](unsigned i) {
  if (i < size()) return std::vector<T>::operator[](i);
  return s_default;
 }
};
}
class PartyTactics {
public:
 static void __stdcall ResizeEntries(ECBase::ECDynArray<PartyTacticEntry*>* entries, unsigned n);
};
// FUNCTION: 0x007AF2E0
void __stdcall PartyTactics::ResizeEntries(ECBase::ECDynArray<PartyTacticEntry*>* entries, unsigned n) {
 unsigned old = entries->size();
 for (unsigned i=n; i<old; ++i) {
  if ((*entries)[i]) {
   delete (*entries)[i];
   (*entries)[i] = 0;
  }
 }
 entries->resize(n);
 for (unsigned j=old; j<n; ++j) {
  (*entries)[j] = new PartyTacticEntry;
 }
}

