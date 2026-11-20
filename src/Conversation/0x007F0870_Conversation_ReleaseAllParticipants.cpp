#include <intrin.h>
template<class T> class VectorAtOrEmpty { public: static T s_empty; };
class Conversation {
public:
 struct Participant { unsigned int objectId; unsigned char b4, flag5; char pad[14]; };
 char pad0[0x74]; Participant* first; Participant* last;
 __forceinline unsigned size() { _ReadWriteBarrier(); return first ? last-first : 0; }
 __forceinline Participant& at(unsigned i) { if (i < size()) { _ReadWriteBarrier(); return first[i]; } return VectorAtOrEmpty<Participant>::s_empty; }
 bool ReleaseParticipant(unsigned int); bool ReleaseAllParticipants(bool);
};
// FUNCTION: 0x007F0870
bool Conversation::ReleaseAllParticipants(bool onlyMarked) {
 bool result=true;
 for (unsigned i=0; i<size(); ++i) {
  if (!onlyMarked || at(i).flag5) { unsigned int id = at(i).objectId; result &= ReleaseParticipant(id); }
 }
 return result;
}

