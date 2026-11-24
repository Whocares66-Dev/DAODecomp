#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "PartyBackpackChangedMessage.h"
#include "ECBase/ECString.h"
#include <deque>
// The posted entry owns its message (the registry queue holds Messages::PostedMessage).
struct PostedPair { void* first; Messages::Message* second; ~PostedPair() { if (second) delete second; } };
// out of line in the exe
template<> void std::deque<PostedPair>::push_back(const PostedPair&);
PostedPair __cdecl FUN_00524BE0(const ECBase::ECString&);
class GuiFSCommand { public: static void PostMessage(int, const char*); };
// FUNCTION: 0x0051B680
void GuiFSCommand::PostMessage(int unused, const char* text) {
    PostedPair m = FUN_00524BE0(text);
    reinterpret_cast<std::deque<PostedPair>*>(MessageRegistry::Get())->push_back(m);
}


