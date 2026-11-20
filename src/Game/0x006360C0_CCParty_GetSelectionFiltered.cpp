#include <intrin.h>
class EffectsHolder { public: unsigned int GetEffectsFlags(); };
class CCCreature { public: char pad[0x70]; EffectsHolder effects; };
namespace ECBase { template<class T> class ECDynArray { public: int pad; T* first; T* last; static T s_default; __forceinline T& operator[](unsigned i) { T* p = first; unsigned count = p ? (unsigned)(last-p) : 0; if (i < count) { _ReadWriteBarrier(); return p[i]; } return s_default; } }; }
namespace std { template<class T> struct vector { unsigned int size(); void push_back(const T&); }; }
struct Stub { ECBase::ECDynArray<CCCreature*>* GetAddress_0xC(); };
class CCParty { public: char pad0[0x194]; Stub selectedCreatures; void GetSelectionFiltered(unsigned int, std::vector<CCCreature*>*); };
// FUNCTION: 0x006360C0
void CCParty::GetSelectionFiltered(unsigned int flags, std::vector<CCCreature*>* out) {
 ECBase::ECDynArray<CCCreature*>* sel = selectedCreatures.GetAddress_0xC();
 for (unsigned i=0; i < ((std::vector<unsigned>*)sel)->size(); ++i) {
  CCCreature** p = sel->first;
  CCCreature** a;
  if (i < (p ? (unsigned)(sel->last-p) : 0)) { _ReadWriteBarrier(); a = p+i; } else a = &ECBase::ECDynArray<CCCreature*>::s_default;
  if (*a) {
   if (i < (p ? (unsigned)(sel->last-p) : 0)) { _ReadWriteBarrier(); a = sel->first+i; } else a = &ECBase::ECDynArray<CCCreature*>::s_default;
   if (!(flags & (*a)->effects.GetEffectsFlags())) out->push_back((*sel)[i]);
  }
 }
}




