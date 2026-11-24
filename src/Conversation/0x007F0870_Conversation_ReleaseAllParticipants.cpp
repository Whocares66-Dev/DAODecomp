#include "ECBase/ECDynArray.h"
class Conversation {
public:
 struct Participant { unsigned int objectId; unsigned char b4, flag5; char pad[14]; };
 char pad0[0x70];
 ECBase::ECDynArray<Participant> participants;
 bool ReleaseParticipant(unsigned int); bool ReleaseAllParticipants(bool);
};
// FUNCTION: 0x007F0870
bool Conversation::ReleaseAllParticipants(bool onlyMarked) {
 bool result=true;
 for (unsigned i=0; i<participants.size(); ++i) {
  if (!onlyMarked || participants[i].flag5) { unsigned int id = participants[i].objectId; result &= ReleaseParticipant(id); }
 }
 return result;
}
